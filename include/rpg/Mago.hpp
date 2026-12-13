#ifndef RPG_MAGO_HPP
#define RPG_MAGO_HPP

#include "rpg/Personagem.hpp"
#include "rpg/ContadorDeInstancias.hpp"
#include <string>

class Mago final : public Personagem, public ContadorDeInstancias<Mago> {

public:
    Mago(int vida, int mana, const std::string& nome, Arma arma, int nivel = 1);

    [[nodiscard]] int dano_magia() const;

    int habilidadeOfensiva(int consulta) override;
    int habilidadeDefensiva(int consulta) override;

    bool heroico() const override;
};

#endif