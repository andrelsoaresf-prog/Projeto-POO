#include <rpg/Inimigo.hpp>

class Inimigo final : public Personagem{
    int dano_;
public:
    Inimigo::Inimigo(int vida, int mana, const std::string& nome, int dano) : Personagem(vida, mana, nome)
    {}

    void Inimigo::set_dano(int dano){
        if(dano <= 0) { dano_ = 10; }
        else{ dano_ = dano; }
    }

    [[nodiscard]] int Inimigo::dano() const { return dano_; }

    int Inimigo::habilidadeOfensiva(int consulta) override{
        if(consulta == 1) { return dano(); }
        return dano();
    }

    int Inimigo::habilidadeDefensiva(int consulta) override{
        if(consulta == 1) { return 5; }
        if(mana_ >= 20){
            mana_ -= 20;
            dano_ += 10;
            vida_ += 5;
            return 5;
        }
        return 0;
    }
};