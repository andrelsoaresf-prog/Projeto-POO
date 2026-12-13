#include "rpg/Mago.hpp"

Mago::Mago(int vida, int mana, const std::string& nome, Arma arma)
    : Personagem(vida, mana, nome, arma) {
}

int Mago::dano_magia() const {
    return Personagem::arma_.dano();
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

bool Mago::heroico() const{
    return true;
}