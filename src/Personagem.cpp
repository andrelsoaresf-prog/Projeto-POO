#include "rpg/Personagem.hpp"
#include <algorithm>
#include <utility>

Personagem::Personagem(int vida, int mana, const std::string& nome, Arma arma, int nivel)
    : arma_(arma) {
    set_nivel(nivel);
    set_nome(nome);
    set_vida(vida + 2 * nivel_);
    set_mana(mana + 2 * nivel_);
}

void Personagem::set_vida(int vida) {
    if (vida <= 0) {
        vida_ = 10;
    } else {
        vida_ = vida;
    }
}

void Personagem::set_mana(int mana) {
    if (mana <= 0) {
        mana_ = 10;
    } else {
        mana_ = mana;
    }
}

void Personagem::set_nivel(int nivel) {
    nivel_ = std::clamp(nivel, 1, 20);
}

void Personagem::set_nome(std::string nome) {
    if (nome.empty()) {
        nome_ = "Nome genérico";
    } else {
        nome_ = std::move(nome);
    }
}

void Personagem::recebe_dano(int dano) {
    if (dano > 0) {
        vida_ = (vida_ - dano < 0) ? 0 : (vida_ - dano);
    }
}

int Personagem::vida() const {
    return vida_;
}

int Personagem::mana() const {
    return mana_;
}

int Personagem::nivel() const {
    return nivel_;
}

const std::string Personagem::nome() const {
    return nome_;
}

std::string Personagem::ficha() {
    int cura = habilidadeDefensiva(1);
    int dano = habilidadeOfensiva(1);

    return "Ficha de " + nome_ + " [Nv: " + std::to_string(nivel_) +
           " | Cura: " + std::to_string(cura) +
           " | Dano: " + std::to_string(dano) +
           " | HP: " + std::to_string(vida_) +
           " | Mana: " + std::to_string(mana_) + "]";
}

std::ostream& operator<<(std::ostream& os, const Personagem& p) {
    os << p.nome() << " (Nv " << p.nivel() << ") [Vida: " << p.vida() << " | Mana: " << p.mana() << "]";
    return os;
}