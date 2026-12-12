#include "rpg/Arma.hpp"

Arma::Arma(std::string nome, int dano){
    set_nome(nome);
    set_dano(dano);
}

void Arma::set_nome (std::string nome){
    if(nome.empty()){
        nome_ = "Sem nome";
    } else{
        nome_ = nome;
    }
}

void Arma::set_dano(int dano){
    if(dano < 0){
        dano_ = 0;
    } else {
        dano_ = dano;
    }
}

[[nodiscard]] std::string Arma::nome() const{ return nome_; }
[[nodiscard]] int Arma::dano() const{ return dano_; }


