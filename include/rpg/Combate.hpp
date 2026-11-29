#ifndef RPG_COMBATE_HPP
#define RPG_COMBATE_HPP

#include "rpg/Personagem.hpp"
#include <memory>
#include <string>
#include <vector>
#include <random>

class Combate : private std::vector<std::unique_ptr<Personagem>> {
public:
    Combate() = default;

    using std::vector<std::unique_ptr<Personagem>>::size;
    using std::vector<std::unique_ptr<Personagem>>::empty;
    using std::vector<std::unique_ptr<Personagem>>::begin;
    using std::vector<std::unique_ptr<Personagem>>::end;

    Combate& operator+=(std::unique_ptr<Personagem> p);

    std::string simularRodada();
};

#endif