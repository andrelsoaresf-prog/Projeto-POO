#include "rpg/Mago.hpp"

Mago::Mago(int vida, int mana, const std::string& nome, Arma arma, int nivel)
    : Personagem(vida, mana, nome, arma, nivel) {
}

int Mago::dano_magia() const {
    return Personagem::arma_.dano() + nivel_;
}

int Mago::habilidadeOfensiva(int consulta) {
    if (consulta == 1) {
        return dano_magia();
    }

    if (mana_ >= 10) {
        mana_ -= 10;
        return dano_magia();
    }

    return dano_magia()/2;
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

bool Mago::heroico() const {
    return true;
}