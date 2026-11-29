#include <rpg/Guerreiro.hpp>
#include <random>

class Guerreiro final : public Personagem, public AtaqueCritico{
    int dano_arma_;
    int critico_;
public:
    Guerreiro::Guerreiro(int vida, int mana, const std::string& nome, int dano, int critico=50) : Personagem(vida, mana, nome)
    {set_dano_arma(dano); set_critico(critico);}

    [[nodiscard]] int Guerreiro::dano_arma() const { return dano_arma_; }
    [[nodiscard]] int Guerreiro::critico() const { return critico_; }

    void Guerreiro::set_dano_arma(int dano){
        if(dano <= 0) { dano_arma_ = 10; }
        else{ dano_arma_ = dano; }
    }

    void Guerreiro::set_critico(int critico){
        if(critico <= 0) { critico_ = 10; }
        else{ critico_ = critico; }
    }

    int Guerreiro::DanoCritico(int dano, int critico) const override{
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<int> dist(1, 100);

        int rolagem = dist(gen);
        if(rolagem <= critico) {return dano * 2;}
        return dano;
    }

    int Guerreiro::habilidadeOfensiva(int consulta) override{
        if(consulta == 1){ return dano_arma(); }
        return DanoCritico(dano_arma(), critico());
    }

    int Guerreiro::habilidadeDefensiva(int consulta) override{
        if(consulta == 1){ return 10; }

        if(mana_ >= 20){
            mana_ -= 20;
            vida_ += 10;
            critico_ += 10;
            return 10;
        }
        return 0;
    }
};