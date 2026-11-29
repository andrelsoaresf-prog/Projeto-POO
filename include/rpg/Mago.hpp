#ifndef _MAGO_HPP_
#define _MAGO_HPP_

#include <rpg/Personagem.hpp>

class Mago final : public Personagem{
    int dano_magia_;

public:
    Mago(int vida, int mana, const std::string& nome, int dano);

    [[nodiscard]] int dano_magia() const;

    void set_dano_magia(int dano);

    int habilidadeOfensiva(int consulta) override;

    int habilidadeDefensiva(int consulta) override;
};

#endif