#include "rpg/Inimigo.hpp"

Inimigo::Inimigo(int vida, int mana, const std::string& nome, Arma arma, int nivel)
    : Personagem(vida, mana, nome, arma, nivel) {
}

Inimigo::~Inimigo() {}

int Inimigo::dano() const {
    return Personagem::arma_.dano() + nivel_;
}

void Inimigo::AumentarDano(int aumento) {
    int dano_antigo = Personagem::arma_.dano();
    Personagem::arma_.set_dano(dano_antigo + aumento);
}

int Inimigo::habilidadeOfensiva(int consulta) {
    if (consulta == 1) {
        return dano();
    }
    return dano();
}

int Inimigo::habilidadeDefensiva(int consulta) {
    if (consulta == 1) {
        return 5;
    }
    if (mana_ >= 20) {
        mana_ -= 20;
        AumentarDano(5);
        return 5;
    }
    return 0;
}

bool Inimigo::heroico() const {
    return false;
}