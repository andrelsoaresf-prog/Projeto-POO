**O tema em dois parágrafos:**
Sou um grande fã de RPG e de histórias medievais, além de gostar de programar jogos, e meu objetivo nesse projeto é juntar tudo que aprendi na cadeira de POO com um tema que eu gosto. A classe `Personagem` é usada como classe abstrata por todo ser dentro de um RPG ser um personagem, não podendo existir um "personagem genérico"; as classes `Mago`, `Guerreiro` e `Inimigo` herdam publicamente de `Personagem`, enquanto `Guerreiro` implementa também a interface `AtaqueCritico` para incorporar rolagens de dado via `<random>`.

Na evolução do projeto, o núcleo de domínio foi isolado em uma biblioteca estática (`rpg_lib`) que não conhece nenhuma camada de apresentação, suportando tanto o front-end original de terminal (`rpg_app`) quanto uma segunda interface gráfica em Qt6 Widgets (`JanelaArena` / `rpg_gui`). O domínio conta com o contêiner genérico `RegistroDeArena<T>`, tratamento de erros tipado com `std::optional`, `std::variant` e hierarquia de exceções (`ErroArena`), além da interface `Relatavel` implementada por ambos os front-ends.

| Classe / Módulo | Papel no Domínio / Apresentação | Relação / Herança |
| :--- | :--- | :--- |
| `Personagem` | Representa qualquer combatente do RPG, definindo atributos vitais (vida, mana, nível, nome) e ações de turno. | Classe base abstrata (`Heroico`). |
| `AtaqueCritico` | Define o contrato de golpe crítico capaz de multiplicar o dano causado em combate. | Interface puramente abstrata (sem atributos). |
| `Mago` | Conjurador especializado em ataques mágicos e autocura mediante consumo de mana. | Herança pública de `Personagem` (`final`). |
| `Guerreiro` | Combatente corpo a corpo com chance de golpe crítico e postura defensiva que fortalece o crítico. | Herança pública de `Personagem` e `AtaqueCritico` (`final`). |
| `Inimigo` | Adversário da arena que ataca sem custo de mana e sacrifica mana para aumentar permanentemente seu dano. | Herança pública de `Personagem` (`final`). |
| `Combate` | Gerencia batalhas completas em turnos entre heróis e inimigos até um lado vencer. | Composição com `std::vector<Personagem*>` (ponteiros observadores). |
| `RegistroDeArena<T>` | Template de coleção com posse exclusiva que armazena combatentes ou eventos textuais da arena. | Herança privada de `std::vector<T>` com `static_assert`. |
| `ErrosArena` | Validação funcional (`interpretarFicha`, `std::variant`) e hierarquia de exceções (`ErroFichaInvalida`, `ErroCombatenteAusente`). | Derivadas de `ErroArena` (`std::runtime_error`). |
| `Relatavel` | Interface de domínio pura para componentes capazes de relatar seu estado atual. | Interface abstrata implementada por `PlacarTerminal` e `JanelaArena`. |
| `JanelaArena` | Front-end gráfico em Qt6 Widgets para inscrição, consulta e simulação de combate sobre o núcleo. | Herança múltipla de `QWidget` e `Relatavel`. |

**Como compilar e executar:**
O projeto utiliza CMake com compilação estrita em C++17 (`-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror`) automatizada via `Makefile`:

* **Compilar, executar o terminal e validar o contrato (`-Werror` nos alvos):**
  `make verifica`

* **Compilar e abrir a interface gráfica (Qt6 Widgets):**
  `make gui`

* **Compilar apenas núcleo e terminal sem procurar Qt (`CONSTRUIR_GUI=OFF`):**
  `cmake -S . -B build -DCONSTRUIR_GUI=OFF && cmake --build build`