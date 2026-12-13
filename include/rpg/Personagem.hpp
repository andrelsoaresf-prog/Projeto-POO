#ifndef RPG_PERSONAGEM_HPP
#define RPG_PERSONAGEM_HPP

#include <string>
#include <ostream>
#include "rpg/Arma.hpp"
#include "rpg/Heroico.hpp"

class Personagem : public Heroico {
protected:
    int vida_;
    int mana_;
    int nivel_;
    std::string nome_;
    Arma arma_;

public:
    Personagem(int vida, int mana, const std::string& nome, Arma arma, int nivel = 1);

    virtual ~Personagem() = default;

    void set_vida(int vida);
    void set_mana(int mana);
    void set_nivel(int nivel);
    void set_nome(std::string nome);
    void recebe_dano(int dano);

    [[nodiscard]] int vida() const;
    [[nodiscard]] int mana() const;
    [[nodiscard]] int nivel() const;
    [[nodiscard]] const std::string nome() const;

    virtual int habilidadeOfensiva(int consulta) = 0;
    virtual int habilidadeDefensiva(int consulta) = 0;

    std::string ficha();

    Personagem(const Personagem&) = delete;
    Personagem& operator=(const Personagem&) = delete;
};

std::ostream& operator<<(std::ostream& os, const Personagem& p);

#endif