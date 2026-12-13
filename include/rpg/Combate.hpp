#ifndef RPG_COMBATE_HPP
#define RPG_COMBATE_HPP

#include "rpg/Personagem.hpp"
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Combate {
    std::vector<std::unique_ptr<Personagem>> combatentes_;
    int rodadas_ = 0;

public:
    Combate() = default;

    void Adicionar_Combatente(std::unique_ptr<Personagem> p);
    [[nodiscard]] std::string Comecar_Combate();
    [[nodiscard]] int Verificar_Ganhador() const;

    [[nodiscard]] std::size_t size() const noexcept { return combatentes_.size(); }
    [[nodiscard]] bool empty() const noexcept { return combatentes_.empty(); }
};

#endif