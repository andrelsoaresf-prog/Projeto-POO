#ifndef RPG_INIMIGO_HPP
#define RPG_INIMIGO_HPP

#include "rpg/Personagem.hpp"
#include <string>

class Inimigo final : public Personagem {
    static int vivos_;
    static int criados_;
    int dano_;

public:
    Inimigo(int vida, int mana, const std::string& nome, int dano);
    ~Inimigo() override;

    void set_dano(int dano);
    [[nodiscard]] int dano() const;
    static int vivos();
    static int criados();

    int habilidadeOfensiva(int consulta) override;
    int habilidadeDefensiva(int consulta) override;
};

#endif