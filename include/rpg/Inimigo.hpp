#ifndef RPG_INIMIGO_HPP
#define RPG_INIMIGO_HPP

#include "rpg/Personagem.hpp"
#include "rpg/ContadorDeInstancias.hpp"
#include <string>

class Inimigo final : public Personagem, public ContadorDeInstancias<Inimigo> {

public:
    Inimigo(int vida, int mana, const std::string& nome, Arma arma, int nivel = 1);
    ~Inimigo() override;

    [[nodiscard]] int dano() const;

    void AumentarDano(int aumento);

    int habilidadeOfensiva(int consulta) override;
    int habilidadeDefensiva(int consulta) override;

    bool heroico() const override;
};

#endif