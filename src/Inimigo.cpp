#include "rpg/Inimigo.hpp"

int Inimigo::vivos_ = 0; int Inimigo::criados_ = 0;

Inimigo::Inimigo(int vida, int mana, const std::string& nome, int dano)
    : Personagem(vida, mana, nome) 
    { set_dano(dano); ++vivos_; ++criados_; }

Inimigo::~Inimigo() { --vivos_; }

void Inimigo::set_dano(int dano) {
    if (dano <= 0) {
        dano_ = 10;
    } else {
        dano_ = dano;
    }
}

int Inimigo::dano() const {
    return dano_;
}
int Inimigo::vivos() { return vivos_; }

int Inimigo::criados() { return criados_; }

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
        dano_ += 10;
        vida_ += 5;
        return 5;
    }
    return 0;
}