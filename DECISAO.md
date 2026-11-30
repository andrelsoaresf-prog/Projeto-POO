# Decisões de Arquitetura — Projeto RPG

## 1. Por que a classe base é abstrata?
A classe `Personagem` é abstrata porque, no domínio de um RPG, não existe um "combatente genérico" sem especialização; todo participante de uma batalha pertence a uma classe ou arquétipo específico (`Mago`, `Guerreiro` ou `Inimigo`). Ao tornar `habilidadeOfensiva` e `habilidadeDefensiva` puramente virtuais (`= 0`), o compilador impede a instanciação direta de `Personagem` e obriga toda subclasse concreta a definir suas próprias regras de ataque e defesa, garantindo o comportamento polimórfico esperado pelo método não-virtual `ficha()`.

## 2. Quais formas de herança existem no projeto e o que ficou oculto na herança privada?
O projeto utiliza três formas de herança:
* **Herança pública simples:** `Mago`, `Guerreiro` e `Inimigo` herdam publicamente de `Personagem` (relação *"é um"*), permitindo que sejam manipulados de forma polimórfica por ponteiros ou referências da classe base. Todas são marcadas como `final` para encerrar a hierarquia e evitar derivações acidentais.
* **Herança múltipla com interface:** `Guerreiro` herda publicamente tanto de `Personagem` quanto de `AtaqueCritico`, uma interface puramente abstrata e sem atributos de dados (`sizeof(AtaqueCritico) == sizeof(void*)`) que define o contrato de dano crítico.
* **Herança privada:** `Combate` herda privadamente de `std::vector<std::unique_ptr<Personagem>>` (relação *"é implementado em termos de"*). Com `using`, foram reexpostos apenas `size`, `empty`, `begin` e `end` para consulta e iteração. Ficaram propositalmente ocultos métodos modificadores e de acesso irrestrito como `push_back`, `emplace_back`, `pop_back`, `clear`, `erase` e `operator[]` não-const, garantindo que nenhum código externo remova combatentes ou esvazie a arena arbitrariamente durante a partida, restringindo a entrada exclusivamente ao `operator+=`.

## 3. Como a posse e o tempo de vida dos objetos são geridos?
A posse exclusiva dos objetos polimórficos é gerida por `std::unique_ptr<Personagem>`, tanto no vetor de acervo do `main.cpp` quanto na coleção interna de `Combate`, sem nenhum uso manual de `new` ou `delete`. Como `Personagem` possui destrutor virtual (`virtual ~Personagem() = default;`) e tem os operadores de cópia deletados (`= delete` para evitar *object slicing*), quando os contêineres saem de escopo os destrutores das classes derivadas (`~Inimigo()`, `~Mago()`, `~Guerreiro()`) são invocados corretamente na ordem inversa, liberando toda a memória e zerando os contadores estáticos (`vivos=0`).

## 4. Por que cada operador é membro ou livre?
* **`operator<<` (operador livre):** Foi declarado como função livre (`std::ostream& operator<<(std::ostream& os, const Personagem& p)`) porque o operando da esquerda é `std::ostream` (`std::cout`), uma classe da biblioteca padrão do C++ que não pode ser alterada para receber um método membro. Ele utiliza apenas getters `const` públicos (`nome()`, `vida()`, `mana()`), dispensando `friend`.
* **`operator+=` (operador membro):** Foi declarado como método membro de `Combate` (`Combate& operator+=(std::unique_ptr<Personagem> combatente)`) porque o operando da esquerda é uma instância da própria classe `Combate`, cujo estado interno é alterado ao transferir a posse do ponteiro inteligente para a arena, retornando `*this` por referência.

---

## Registro de Uso de Inteligência Artificial
**Uso de LLM:**
| data | horário | Uso |
| :--- | :--- | :--- |
| 27/11/2026 | 14:13 |usei o Gemini para saber o que escrever exatamente no CMakeLists e no Makefile
| 27/11/2026 | 16:25 |usei o Gemini para tirar duvidas sobre alguns comandos do git 
| 27/11/2026 | 17:22 |usei o Gemini para descobrir como funciona a biblioteca <random>
| 27/11/2026 | 17:22 |usei o Gemini para aprender como renomear os commits que não estavam no imperativo
| 29/11/2026 | 01:30 |usei o Gemini para corrigir erros de sintaxe nos .hpp e .cpp 
| 29/11/2026 | 01:47 |usei o Gemini para corrigir erro de sintaxe dos atributos e métodos statics
| 29/11/2026 | 01:47 |usei o Gemini para entender como o operador << funciona e se a minha ideia de classe Combate daria certo
| 29/11/2026 | 20:22 |usei o Gemini para fazer o contrato.hpp
| 29/11/2026 | 20:22 |usei o Gemini para corrigir o main.cpp de acordo com os requisitos 
| 30/11/2026 | 14:19 |usei o Gemini para me auxiliar na criação do README

**Erros da LLM:**
-Quando fui pedir para me auxiliar em como fazer as classes o Gemini fez o código inteiro sem eu pedir, ai eu só falei para apenas eu codar

**Validação:** Todo o código gerado ou sugerido foi revisado, integrado à hierarquia original de personagens, compilado localmente sem avisos via `make verifica` e testado em execução.