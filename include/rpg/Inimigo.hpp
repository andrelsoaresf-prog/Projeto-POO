#ifndef RPG_INIMIGO_HPP
#define RPG_INIMIGO_HPP

#include "rpg/Personagem.hpp"
#include "rpg/ContadorDeInstancias.hpp"
#include <string>

class Inimigo final : public Personagem, public ContadorDeInstancias<Inimigo>{
    int dano_;

public:
    Inimigo(int vida, int mana, const std::string& nome, int dano);
    ~Inimigo() override;

    void set_dano(int dano);
    [[nodiscard]] int dano() const;

    int habilidadeOfensiva(int consulta) override;
    int habilidadeDefensiva(int consulta) override;
};

#endif