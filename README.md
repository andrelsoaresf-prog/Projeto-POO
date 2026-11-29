**O tema em dois parágrafos:**
Sou um grande fã de rpg e de histórias medievais, além de gostar de programar jogos, e meu objetivo nesse projeto é tentar juntar tudo que aprendi na cadeira de POO com um tema que eu gosto.





| Classe | Papel no Domínio | Relação / Herança |
| :--- | :--- | :--- |
| `Personagem` | ... | Base abstrata (R5) |
| `AtaqueCritico` | ... | Interface pura (R6) |
| `Mago` | ... | Herança pública de `SuaBase` (R7) |
| `Guerreiro` | ... | Herança múltipla pública de `SuaBase` e `SuaInterface` (R7, R8) |
| `SuaColecao` | ... | Herança privada de `std::vector<...>` (R9) |

