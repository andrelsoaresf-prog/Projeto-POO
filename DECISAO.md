# Decisões de Arquitetura — Projeto RPG

## 1. Por que a classe base é abstrata?
A classe `Personagem` é abstrata porque, no domínio de um RPG, não existe um "combatente genérico" sem especialização; todo participante de uma batalha pertence a uma classe ou arquétipo específico (`Mago`, `Guerreiro` ou `Inimigo`). Ao tornar `habilidadeOfensiva` e `habilidadeDefensiva` puramente virtuais (`= 0`), o compilador impede a instanciação direta de `Personagem` e obriga toda subclasse concreta a definir suas próprias regras de ataque e defesa, garantindo o comportamento polimórfico esperado pelo método não-virtual `ficha()`.

## 2. Quais formas de herança existem no projeto e o que ficou oculto na herança privada?
O projeto utiliza três formas de herança:
* **Herança pública simples:** `Mago`, `Guerreiro` e `Inimigo` herdam publicamente de `Personagem` (relação *"é um"*), permitindo que sejam manipulados de forma polimórfica por ponteiros ou referências da classe base. Todas são marcadas como `final` para encerrar a hierarquia e evitar derivações acidentais.
* **Herança múltipla com interface:** `Guerreiro` herda publicamente tanto de `Personagem` quanto de `AtaqueCritico`, uma interface puramente abstrata e sem atributos de dados (`sizeof(AtaqueCritico) == sizeof(void*)`) que define o contrato de dano crítico, assim como `JanelaArena` herda de `QWidget` e `Relatavel`.
* **Herança privada:** `RegistroDeArena<T>` herda privadamente de `std::vector<T>` (relação *"é implementado em termos de"*), enquanto `Combate` utiliza composição (`std::vector<Personagem*>`) para orquestrar os turnos. Com `using`, foram reexpostos apenas `size`, `empty`, `begin` e `end` para consulta e iteração. Ficaram propositalmente ocultos métodos modificadores e de acesso irrestrito como `push_back`, `emplace_back`, `pop_back`, `clear`, `erase` e `operator[]` não-const, garantindo que nenhum código externo remova combatentes ou esvazie a arena arbitrariamente, restringindo a entrada exclusivamente ao `operator+=` (e `Adicionar_Combatente` em `Combate`).

## 3. Como a posse e o tempo de vida dos objetos são geridos?
A posse exclusiva dos objetos polimórficos é gerida por `std::unique_ptr<Personagem>`, tanto no vetor de acervo do `main.cpp` quanto na coleção interna de `RegistroDeArena<std::unique_ptr<Personagem>>`, sem nenhum uso manual de `new` ou `delete`. Como `Personagem` possui destrutor virtual (`virtual ~Personagem() = default;`) e tem os operadores de cópia deletados (`= delete` para evitar *object slicing*), quando os contêineres saem de escopo os destrutores das classes derivadas (`~Inimigo()`, `~Mago()`, `~Guerreiro()`) são invocados corretamente na ordem inversa, liberando toda a memória e zerando os contadores estáticos (`vivos=0`).

## 4. Por que cada operador é membro ou livre?
* **`operator<<` (operador livre):** Foi declarado como função livre (`std::ostream& operator<<(std::ostream& os, const Personagem& p)`) porque o operando da esquerda é `std::ostream` (`std::cout`), uma classe da biblioteca padrão do C++ que não pode ser alterada para receber um método membro. Ele utiliza apenas getters `const` públicos (`nome()`, `vida()`, `mana()`, `nivel()`), dispensando `friend`.
* **`operator+=` (operador membro):** Foi declarado como método membro de `RegistroDeArena<T>` (`RegistroDeArena& operator+=(T item)`) porque o operando da esquerda é uma instância da própria coleção da arena, cujo estado interno é alterado ao receber a posse do elemento por movimentação, retornando `*this` por referência.

---

## O que o compilador disse (Unidade III — V1)

### Quebra 1: Instanciar `RegistroDeArena` com um tipo proibido (`int&`)
Ao declarar `RegistroDeArena<int&> quebra_referencia;` no `src/main.cpp`, o primeiro `static_assert` (`!std::is_reference_v<T>`) disparou imediatamente na definição do template:

    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/include/rpg/RegistroDeArena.hpp: In instantiation of 'class RegistroDeArena<int&>':
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/src/main.cpp:22:31:   required from here
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/include/rpg/RegistroDeArena.hpp:14:25: error: static assertion failed: RegistroDeArena nao aceita referencias: o registro deve deter a posse dos elementos.
       14 |     static_assert(!std::is_reference_v<T>,
          |                   ^~~~~~~~~~~~~~~~~~~~~~~
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/include/rpg/RegistroDeArena.hpp:14:25: note: '!(bool)std::is_reference_v<int&>' evaluates to false

### Quebra 2: Trocar `if constexpr` por `if` comum em `resumoGeral()`
Ao substituir `if constexpr (std::is_same_v<T, std::string>)` por `if` comum no `include/rpg/RegistroDeArena.hpp`, o compilador tentou compilar ambos os ramos para as duas instanciações usadas no `main.cpp`, falhando no ramo de ponteiro quando `T = std::string` (e no ramo de concatenação textual quando `T = std::unique_ptr<Personagem>`):

    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/include/rpg/RegistroDeArena.hpp: In instantiation of 'std::string RegistroDeArena<T>::resumoGeral() const [with T = std::__cxx11::basic_string<char>; std::string = std::__cxx11::basic_string<char>]':
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/src/main.cpp:58:82:   required from here
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/include/rpg/RegistroDeArena.hpp:44:45: error: base operand of '->' has non-pointer type 'const std::__cxx11::basic_string<char>'
       44 |                 saida += "- Combatente: " + item->nome() +
          |                                             ^~
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/include/rpg/RegistroDeArena.hpp:45:52: error: base operand of '->' has non-pointer type 'const std::__cxx11::basic_string<char>'
       45 |                          " (HP: " + std::to_string(item->vida()) + ")\n";
          |                                                    ^~

### Quebra 3: Acrescentar valor em `MotivoRecusa` sem tratar no `switch`
Ao adicionar `FadigaExtrema` ao `enum class MotivoRecusa` sem atualizar o `switch` da função `descrever()`, o compilador acusou o caso em falta com a flag `[-Wswitch]`:

    In file included from include/rpg/RegistroDeArena.hpp:9,
                     from include/rpg/Combate.hpp:5,
                     from src/main.cpp:1:
    include/rpg/ErrosArena.hpp: In function 'std::string_view descrever(MotivoRecusa)':
    include/rpg/ErrosArena.hpp:53:12: warning: enumeration value 'FadigaExtrema' not handled in switch [-Wswitch]
       53 |     switch (motivo) {
          |            ^

---

## Unidade III — Decisões de Projeto

### 5. Por que a sua classe virou um template?
Na Unidade II, a arena encapsulava exclusivamente um vetor de ponteiros de `Personagem` para gerir os inscritos. Sem generalizar essa estrutura em `RegistroDeArena<T>`, seria necessário duplicar a mesma lógica de armazenamento protegido, inserção via `operator+=` e geração de listagem para criar um registro de eventos textuais (`RegistroDeArena<std::string>`) ou qualquer outro registro de partida (como histórico de turnos ou inventário).

### 6. Qual a razão de domínio de cada restrição?
* **`!std::is_reference_v<T>`:** O registro da arena detém a posse exclusiva dos combatentes e dos registros históricos inscritos durante o combate; se alguém instanciar `RegistroDeArena` com um tipo de referência (`int&` ou `Personagem&`), o objeto referenciado pode ser destruído fora da arena enquanto o registro ainda tenta acessá-lo, gerando referências pendentes (*dangling references*).
* **`std::is_move_constructible_v<T>`:** Como a arena armazena combatentes polimórficos não-copiáveis (`std::unique_ptr<Personagem>`) e precisa realocar a memória interna conforme novos participantes entram na batalha, instanciar o template com um tipo que não suporta movimentação impediria o crescimento seguro da arena sem cópias.

### 7. Por que cada operação de erro tem a forma que tem?
* **`std::optional` (`buscarResumoPorNome`):** A ausência de um combatente em uma consulta por nome é um resultado esperado do domínio (o jogador pesquisou um personagem que não entrou naquela arena), pelo que quem chama segue o fluxo normal verificando `has_value()` sem necessidade de interromper a execução.
* **`std::variant<FichaCombatente, MotivoRecusa>` (`interpretarFicha`):** Ao validar uma ficha submetida à arena, quem chama precisa saber exatamente qual regra falhou (nome vazio, vida nula, mana negativa ou nível inválido) para exibir o motivo específico ou tomar decisões diferentes conforme o caso.
* **Exceções (`ErroFichaInvalida` e `ErroCombatenteAusente` derivadas de `ErroArena`):** Em `exigirFicha` e `consultarPosicao`, o chamador assume o contrato de que os dados ou o índice são válidos e precisa do resultado diretamente; quando a pré-condição falha, não há valor válido a devolver e o desenrolar da pilha via exceção impede o avanço com um estado corrompido.

### 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?
A base `ContadorDeInstancias<T>` não possui destrutor virtual porque nunca é usada para posse polimórfica nem apagada através de um ponteiro `ContadorDeInstancias<T>*` (o polimorfismo ocorre apenas via `Personagem`), o que evita adicionar o ponteiro oculto da *vtable* e o custo de despacho dinâmico a uma classe que só faz contagem estática. Os construtores e o destrutor são `protected` para impedir que qualquer código instancie um `ContadorDeInstancias<T>` avulso fora da hierarquia, garantindo que os contadores só sejam alterados quando uma subclasse real (`Mago`, `Guerreiro` ou `Inimigo`) nasce ou morre.

---

## O que o compilador disse (Unidade III — V2 / Qt6)

### Quebra 1: Desligar o `CMAKE_AUTOMOC` no `CMakeLists.txt`
Ao comentar `set(CMAKE_AUTOMOC ON)` no `CMakeLists.txt` e recompilar, todos os arquivos `.cpp` compilaram normalmente, mas o erro ocorreu na **etapa de ligação (linker `ld`)**, porque a macro `Q_OBJECT` de `JanelaArena` declara métodos virtuais e de meta-objeto que só existem quando o `moc` gera o código auxiliar:

    [100%] Linking CXX executable rpg_gui
    /usr/bin/ld: CMakeFiles/rpg_gui.dir/src/main_gui.cpp.o: na função "JanelaArena::~JanelaArena()":
    main_gui.cpp:(.text._ZN11JanelaArenaD2Ev[_ZN11JanelaArenaD5Ev]+0x13): referência não definida para "vtable for JanelaArena"
    /usr/bin/ld: CMakeFiles/rpg_gui.dir/src/JanelaArena.cpp.o: na função "JanelaArena::JanelaArena(QWidget*)":
    JanelaArena.cpp:(.text+0x73): referência não definida para "vtable for JanelaArena"
    collect2: error: ld returned 1 exit status

### Quebra 2: Inverter a ordem das bases na herança múltipla (`Relatavel` antes de `QWidget`)
Ao alterar `class JanelaArena : public Relatavel, public QWidget` no `src/JanelaArena.hpp`, o código gerado pelo `moc` assumiu que a primeira base da classe era a subclasse de `QObject` e falhou logo na primeira referência a `Relatavel`:

    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/build/rpg_gui_autogen/UVLADIE3JM/moc_JanelaArena.cpp:88:45: error: 'staticMetaObject' is not a member of 'Relatavel'
       88 |     QMetaObject::SuperData::link<Relatavel::staticMetaObject>(),
          |                                             ^~~~~~~~~~~~~~~~
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/build/rpg_gui_autogen/UVLADIE3JM/moc_JanelaArena.cpp:88:62: error: template argument 1 is invalid
       88 |     QMetaObject::SuperData::link<Relatavel::staticMetaObject>(),
          |                                                              ^
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/build/rpg_gui_autogen/UVLADIE3JM/moc_JanelaArena.cpp:136:23: error: 'qt_metacast' is not a member of 'Relatavel'
      136 |     return Relatavel::qt_metacast(_clname);
          |                       ^~~~~~~~~~~

### Quebra 3: Derivar de duas classes `QObject` ao mesmo tempo (`QWidget` e `QLabel`)
Ao criar a classe temporária `class TesteDiamanteQt : public QWidget, public QLabel` com `Q_OBJECT` no `src/JanelaArena.hpp`, tanto o gerador `moc` quanto o compilador `g++` rejeitaram o diamante não-virtual de `QObject`:

    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/src/JanelaArena.hpp:69: Warning: Class TesteDiamanteQt inherits from two QObject subclasses QWidget and QLabel. This is not supported!
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/src/JanelaArena.hpp:69:7: error: direct base 'QWidget' inaccessible in 'TesteDiamanteQt' due to ambiguity [-Werror=inaccessible-base]
       69 | class TesteDiamanteQt : public QWidget, public QLabel {
          |       ^~~~~~~~~~~~~~~
    /home/andre-luis/Área de trabalho/POO/C++/Projeto-POO/build/rpg_gui_autogen/UVLADIE3JM/moc_JanelaArena.cpp:210:21: error: 'QObject' is an ambiguous base of 'TesteDiamanteQt'
      210 |     return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
          |                     ^~~~~

---

## Unidade III — O Segundo Front-End

### 9. O que mudou de lugar no seu código para que a GUI fosse possível?
A lógica de validação de fichas (`interpretarFicha`, `exigirFicha` e `descrever`), o armazenamento polimórfico (`RegistroDeArena<std::unique_ptr<Personagem>>`), as regras de combate (`Combate`) e as hierarquias de personagens já haviam sido isolados na biblioteca estática `rpg_lib` (`include/rpg/` e `src/*.cpp` de domínio), deixando no `src/main.cpp` apenas a leitura/escrita via `std::cout`; para o segundo front-end, foi necessário apenas criar a interface pura `Relatavel` no núcleo (implementada tanto por `PlacarTerminal` quanto por `JanelaArena`), promover o atributo `nivel_` para a classe base `Personagem` e criar os arquivos exclusivos da interface (`src/JanelaArena.hpp`, `src/JanelaArena.cpp` e `src/main_gui.cpp`).

### 10. Como se liga e desliga a GUI, e o que acontece com o `find_package` quando ela está desligada?
A construção da interface gráfica é controlada pela opção `CONSTRUIR_GUI` no `CMakeLists.txt` (ligada com `cmake -S . -B build -DCONSTRUIR_GUI=ON` ou `make gui`, e desligada com `cmake -S . -B build -DCONSTRUIR_GUI=OFF` ou `make sem-gui`). Quando `CONSTRUIR_GUI=OFF`, todo o bloco condicional `if(CONSTRUIR_GUI) ... endif()` é ignorado pelo CMake, de modo que `find_package(Qt6 REQUIRED COMPONENTS Widgets)`, `CMAKE_AUTOMOC` e o alvo `rpg_gui` não são sequer executados ou procurados no sistema, compilando apenas `rpg_lib` e `rpg_app`.

### 11. O Qt cria widgets com `new` e você não escreve `delete`. Isso contradiz o que você aprendeu sobre posse?
Não contradiz, pois o Qt implementa uma disciplina própria de posse baseada na árvore de objetos (*Object Tree*), na qual cada widget criado com `new` recebe `this` (`JanelaArena`) ou um layout vinculado a ela como pai e tem sua memória liberada automaticamente quando o pai é destruído. No projeto, a fronteira entre as duas disciplinas ocorre nos métodos da `JanelaArena`: o núcleo (`arena_`) mantém posse exclusiva dos `Personagem` via `std::unique_ptr`, enquanto a janela possui os widgets (`QLineEdit`, `QComboBox`, `QListWidget`, `QPushButton`, `QLabel`) e apenas lê strings (`ficha()`, `descrever()`, `what()`) sem transferir posse de ponteiros entre os dois lados.

### 12. O Qt proíbe duas bases `QObject` em vez de resolvê-las com herança virtual. Por quê?
Por uma razão de domínio do próprio framework: todo `QObject` representa uma entidade única com identidade própria na árvore de objetos (um nome, um único ponteiro de pai, uma lista de filhos e um conjunto de conexões de sinais e slots). Sem herança virtual existiriam duas identidades separadas no mesmo objeto, mas se o Qt usasse herança virtual para unificá-las em um único `QObject` compartilhado, duas classes concretas como `QWidget` e `QLabel` disputariam a mesma identidade, o mesmo estado interno de geometria/eventos e o mesmo ciclo de destruição, além de quebrar o `moc`, que modela apenas uma cadeia de herança única.

---

## Registro de Uso de Inteligência Artificial
**Uso de LLM:**
| data | horário | Uso |
| :--- | :--- | :--- |
| 27/11/2026 | 14:13 | usei o Gemini para saber o que escrever exatamente no CMakeLists e no Makefile |
| 27/11/2026 | 16:25 | usei o Gemini para tirar duvidas sobre alguns comandos do git |
| 27/11/2026 | 17:22 | usei o Gemini para descobrir como funciona a biblioteca `<random>` |
| 27/11/2026 | 17:22 | usei o Gemini para aprender como renomear os commits que não estavam no imperativo |
| 29/11/2026 | 01:30 | usei o Gemini para corrigir erros de sintaxe nos .hpp e .cpp |
| 29/11/2026 | 01:47 | usei o Gemini para corrigir erro de sintaxe dos atributos e métodos statics |
| 29/11/2026 | 01:47 | usei o Gemini para entender como o operador `<<` funciona e se a minha ideia de classe Combate daria certo |
| 29/11/2026 | 20:22 | usei o Gemini para fazer o contrato.hpp |
| 29/11/2026 | 20:22 | usei o Gemini para corrigir o main.cpp de acordo com os requisitos |
| 30/11/2026 | 14:19 | usei o Gemini para me auxiliar na criação do README |
| 03/12/2026 | 21:03 | usei o Gemini para me ensinar como fazer os templates e fazer a parte do `if constexpr` que não foi ensinado em sala |
| 03/12/2026 | 21:22 | usei o Gemini para me ajudar como fazer o ErrosArena.cpp |
| 03/12/2026 | 21:27 | usei o Gemini para fazer o main.cpp com todas os requisitos da atividade |
| 03/12/2026 | 21:48 | usei o Gemini para me ajudar a fazer as respostas do DECISAO.md de forma mais organizada |
| 12/12/2026 | 22:35 | usei o Gemini para aprender os fundamentos do Qt6 Widgets, configurar a compilação condicional no CMakeLists.txt e estruturar a classe JanelaArena com layouts e connects modernos |
| 12/12/2026 | 23:02 | usei o Gemini para me ajudar a fazer o Bloco C e fazer a interface gráfica ficar colorida |
| 13/12/2026 | 15:35 | usei o Gemini para adicionar o atributo nivel na classe base Personagem e atualizar a JanelaArena com QComboBox para selecao de classe e arma e simulacao de combate |
| 13/12/2026 | 15:52 | usei o Gemini para estruturar o registro das tres quebras do Qt6 e as respostas finais (perguntas 9 a 12) no DECISAO.md |
| 14/12/2026 | 21:27 | usei o Claude para ver os erros e falhas nas lógicas do projeto
| 14/12/2026 | 21:35 | usei o Gemini para revisar e corrigir a duplicacao de lista na JanelaArena, implementar Relatavel no terminal (PlacarTerminal) e refinar as respostas 2, 4 e 12 do DECISAO.md |

**Erros da LLM:**
- Quando fui pedir para me auxiliar em como fazer as classes o Gemini fez o código inteiro sem eu pedir, ai eu só falei para apenas eu codar.
- Sugeriu inicialmente o uso de `std::pointer_traits` dentro do `operator+=` de `RegistroDeArena.hpp` (que falharia ao instanciar com `std::string`) e sugeriu rodar `make` sem `-Wall` no alvo executável para disparar o aviso `-Wswitch` na Quebra 3, corrigido em seguida com a simplificação do `operator+=` e a execução direta com `g++ -Wall -Wextra`.
- Para configurar o IntelliSense do Qt6 no VS Code, o assistente indicou apenas ativar `CMAKE_EXPORT_COMPILE_COMMANDS ON` no `CMakeLists.txt`, omitindo que o arquivo é gerado dentro de `build/` e precisa ser linkado na raiz do projeto para a extensão C/C++ reconhecer os includes do Qt.
- Na estruturação inicial do Bloco B, o assistente sugeriu colocar `JanelaArena.hpp` dentro de `include/rpg/`, o que misturaria cabeçalhos dependentes do Qt no diretório do núcleo; identifiquei o risco para o requisito A1 e mantive o cabeçalho da janela isolado em `src/JanelaArena.hpp`.
- Identifiquei que o assistente havia definido o limite de nível em `ErrosArena.hpp` na etapa anterior sem ter criado o atributo correspondente nas classes de personagem, corrigindo essa inconsistência no domínio.
- Na primeira versão da GUI, o assistente havia criado um vetor auxiliar `historicoInscritos_` na `JanelaArena` para alimentar a classe `Combate` e redigido a Resposta 12 invertendo o efeito da herança virtual sobre a identidade de `QObject`; refatorei `Combate` para operar diretamente sobre os ponteiros da `arena_` e corrigi o argumento técnico no `DECISAO.md`.

**Validação:** Todo o código gerado ou sugerido foi revisado, integrado à hierarquia original de personagens, compilado localmente sem avisos via `make verifica` e testado em execução.