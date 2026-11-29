#include <rpg/Personagem.hpp>
#include <string>
#include <random>

class Personagem{
protected:
int vida_;
int mana_;
std::string nome_;

public:
    Personagem::Personagem(int vida, int mana, const std::string& nome)
    {set_mana(mana); set_nome(nome); set_vida(vida);}

    virtual Personagem::~Personagem() = default;

    void Personagem::set_vida(int vida){
        if (vida <= 0) { vida_ = 10; }
        else { vida_ = vida; }
    }

    void Personagem::set_mana(int mana){
        if (mana <= 0) { mana_ = 10; }
        else { mana_ = mana; }
    }

    void Personagem::set_nome(std::string nome){
        if(nome.empty()) { nome_ = "Nome genérico";}
        else { nome_ = std::move(nome); }
    }

    void Personagem::recebe_dano(int dano) {
    if (dano > 0) {
        vida_ = (vida_ - dano < 0) ? 0 : (vida_ - dano);
    }
}

    [[nodiscard]] int Personagem::vida() const { return vida_; }
    [[nodiscard]] int Personagem::mana() const { return mana_; }
    [[nodiscard]] const std::string Personagem::nome() const { return nome_; }

    virtual int Personagem::habilidadeOfensiva(int consulta) = 0;
    virtual int Personagem::habilidadeDefensiva(int consulta) = 0;

    std::string Personagem::ficha() {
        int cura = habilidadeDefensiva(1);
        int dano = habilidadeOfensiva(1);

        return "Ficha de: " + nome_ + "(Recuperou: " + std::to_string(cura) +
           " | Dano causado: " + std::to_string(dano) +
           " | HP: " + std::to_string(vida_) +
           " | Mana: " + std::to_string(mana_) + ")";
    }

    Personagem::Personagem(const Personagem&) = delete;
    Personagem& Personagem::operator=(const Personagem&) = delete;
};