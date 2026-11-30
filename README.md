**O tema em dois parágrafos:**
Sou um grande fã de rpg e de histórias medievais, além de gostar de programar jogos, e meu objetivo nesse projeto é tentar juntar tudo que aprendi na cadeira de POO com um tema que eu gosto. A classe personagem é usada como classe abstrata por todo ser dentro de um rpg ser um personagem, e não pode existir um "personagem genérico", as classes mago, guerreiro e inimigo são personagem que herdam de forma publica a classe personagem, e a classe guerreiro herda de forma publica a interface de ataquecritico para ter pelo menos uma pequena menção aos dados de rpg, utilizando a biblioteca random.
E a ultima classe Combate herdando de forma privada um vetor de personagens que tentei simular de forma simples um combate de turnos de um rpg.



| Classe | Papel no Domínio | Relação / Herança |
| :--- | :--- | :--- |
| `Personagem` | Representa qualquer combatente do RPG, definindo atributos vitais (vida, mana, nome) e ações básicas de turno. | Classe base abstrata. |
| `AtaqueCritico` | Define o contrato de golpe crítico capaz de multiplicar o dano causado em combate. | Interface puramente abstrata (sem atributos). |
| `Mago` | Conjurador especializado em ataques mágicos e autocura mediante consumo de mana. | Herança pública de Personagem (final). |
| `Guerreiro` | Combatente corpo a corpo com chance de golpe crítico e postura defensiva que fortalece o crítico. | Herança pública de Personagem e AtaqueCritico (final). |
| `Inimigo` | Adversário da arena que ataca sem custo de mana e sacrifica mana para aumentar permanentemente seu dano. | Herança pública de Personagem (final). |
| `Combate` | Gerencia a arena de batalha, inscrevendo combatentes e orquestrando a execução de cada rodada. | Herança privada de `std::vector<std::unique_ptr<Personagem>>` |

**Como compilar:**
O projeto utiliza CMake com compilação estrita em C++17 (`-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror`) automatizada via `Makefile`:

* **Compilar, executar e validar o contrato (portão de verificação):**
  ```bash
  make verifica
  ```

**Saída real  do terminal:**
```
=== 1. o acervo polimorfico ===
Ficha de: Merlin(Recuperou: 30 | Dano causado: 35 | HP: 100 | Mana: 80)
Ficha de: Arthur(Recuperou: 10 | Dano causado: 25 | HP: 150 | Mana: 40)
Ficha de: Malakor(Recuperou: 5 | Dano causado: 20 | HP: 120 | Mana: 50)

=== 2. os operadores ===
Merlin [Vida: 100 | Mana: 80]
Arthur [Vida: 150 | Mana: 40]
Malakor [Vida: 120 | Mana: 50]
Inscritos na arena: 3
--- Inicio da Rodada ---
Morgana recuperou 30 de vida e causou 30 de dano em Lancelot (HP restante do alvo: 110)
Lancelot recuperou 10 de vida e causou 44 de dano em Goblin Rei (HP restante do alvo: 66)
Goblin Rei recuperou 5 de vida e causou 28 de dano em Morgana (HP restante do alvo: 92)

=== 3. os contadores ===
dentro do escopo:
vivos=2 criados=2
depois do escopo:
vivos=0
vivos=0
```
