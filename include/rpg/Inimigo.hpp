#ifndef RPG_INIMIGO_HPP
#define RPG_INIMIGO_HPP

#include "rpg/Personagem.hpp"
#include <string>

class Inimigo final : public Personagem {
    int dano_;

public:
    Inimigo(int vida, int mana, const std::string& nome, int dano);

    void set_dano(int dano);
    [[nodiscard]] int dano() const;

    int habilidadeOfensiva(int consulta) override;
    int habilidadeDefensiva(int consulta) override;
};

#endif