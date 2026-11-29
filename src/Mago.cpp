#include "rpg/Mago.hpp"

Mago::Mago(int vida, int mana, const std::string& nome, int dano)
    : Personagem(vida, mana, nome) {
    set_dano_magia(dano);
}

int Mago::dano_magia() const {
    return dano_magia_;
}

void Mago::set_dano_magia(int dano) {
    if (dano <= 0) {
        dano_magia_ = 10;
    } else {
        dano_magia_ = dano;
    }
}

int Mago::habilidadeOfensiva(int consulta) {
    if (consulta == 1) {
        return dano_magia();
    }

    if (mana_ >= 10) {
        mana_ -= 10;
        return dano_magia();
    }
    return 0;
}

int Mago::habilidadeDefensiva(int consulta) {
    if (consulta == 1) {
        return 30;
    }

    if (mana_ >= 15) {
        mana_ -= 15;
        vida_ += 30;
        return 30;
    }
    return 0;
}