#ifndef ARMA_HPP
#define ARMA_HPP

#include <string>

class Arma{
    std::string nome_;
    int dano_;

public:
    Arma(std::string nome, int dano);

    void set_nome (std::string nome);

    void set_dano(int dano);

    [[nodiscard]] std::string nome() const;
    [[nodiscard]] int dano() const;
    
};




#endif