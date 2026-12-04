#ifndef RPG_GUERREIRO_HPP
#define RPG_GUERREIRO_HPP

#include "rpg/AtaqueCritico.hpp"
#include "rpg/Personagem.hpp"
#include "rpg/ContadorDeInstancias.hpp"
#include <string>

class Guerreiro final : public Personagem, public AtaqueCritico, public ContadorDeInstancias<Guerreiro> {
    int dano_arma_;
    int critico_;

public:
    Guerreiro(int vida, int mana, const std::string& nome, int dano, int critico = 50);

    [[nodiscard]] int dano_arma() const;
    [[nodiscard]] int critico() const;

    void set_dano_arma(int dano);
    void set_critico(int critico);

    int DanoCritico(int dano, int critico) const override;
    int habilidadeOfensiva(int consulta) override;
    int habilidadeDefensiva(int consulta) override;
};

#endif