#include "rpg/Combate.hpp"
#include "rpg/Guerreiro.hpp"
#include "rpg/Inimigo.hpp"
#include "rpg/Mago.hpp"
#include "rpg/Personagem.hpp"
#include "rpg/contrato.hpp"

#include <iostream>
#include <memory>
#include <vector>

int main() {
    {
        std::cout << "=== 1. o acervo polimorfico ===\n";
        std::vector<std::unique_ptr<Personagem>> acervo;
        acervo.push_back(std::make_unique<Mago>(100, 80, "Merlin", 35));
        acervo.push_back(std::make_unique<Guerreiro>(150, 40, "Arthur", 25, 70));
        acervo.push_back(std::make_unique<Inimigo>(120, 50, "Malakor", 20));

        for (const auto& p : acervo) {
            std::cout << p->ficha() << "\n";
        }

        std::cout << "\n=== 2. os operadores ===\n";
        for (const auto& p : acervo) {
            std::cout << *p << "\n";
        }

        Combate arena;
        arena += std::make_unique<Mago>(90, 60, "Morgana", 30);
        arena += std::make_unique<Guerreiro>(140, 30, "Lancelot", 22, 60);
        arena += std::make_unique<Inimigo>(110, 40, "Goblin Rei", 18);

        std::cout << "Inscritos na arena: " << arena.size() << "\n";
        std::cout << arena.simularRodada();

        std::cout << "\n=== 3. os contadores ===\n";
        std::cout << "dentro do escopo:\n";
        std::cout << "vivos=" << Inimigo::vivos()
                  << " criados=" << Inimigo::criados() << "\n";
    }

    std::cout << "depois do escopo:\n";
    std::cout << "vivos=" << Inimigo::vivos() << "\n";
    std::cout << "vivos=" << Inimigo::vivos() << "\n";

    return 0;
}