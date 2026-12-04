#ifndef RPG_MAGO_HPP
#define RPG_MAGO_HPP

#include "rpg/Personagem.hpp"
#include "rpg/ContadorDeInstancias.hpp"
#include <string>

class Mago final : public Personagem, public ContadorDeInstancias<Mago> {
    int dano_magia_;

public:
    Mago(int vida, int mana, const std::string& nome, int dano);

    [[nodiscard]] int dano_magia() const;
    void set_dano_magia(int dano);

    int habilidadeOfensiva(int consulta) override;
    int habilidadeDefensiva(int consulta) override;
};

#endif