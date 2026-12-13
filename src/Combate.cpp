#include "rpg/Combate.hpp"
#include <utility>

void Combate::Adicionar_Combatente(std::unique_ptr<Personagem> p) {
    if (p) {
        combatentes_.push_back(std::move(p));
    }
}

std::string Combate::Comecar_Combate() {
    if (combatentes_.size() < 2) {
        return "Combatentes insuficientes\n";
    }

    std::string log;
    int ganhador = -1;
    constexpr int MAX_RODADAS = 100;

    while (ganhador == -1 && rodadas_ < MAX_RODADAS) {
        ++rodadas_;
        log += "===== RODADA: " + std::to_string(rodadas_) + " =====\n";

        for (auto& p1 : combatentes_) {
            if (p1->vida() <= 0) {
                continue;
            }

            for (auto& p2 : combatentes_) {
                if (p1 == p2 || p2->vida() <= 0) {
                    continue;
                }

                if (p1->heroico() != p2->heroico()) {
                    int dano = p1->habilidadeOfensiva(0);
                    p2->recebe_dano(dano);
                    log += p1->nome() + " atacou e " + p2->nome() + " tomou " +
                           std::to_string(dano) + " de dano (HP: " +
                           std::to_string(p2->vida()) + ")\n";
                } else {
                    if (p1->heroico()) {
                        int cura = p1->habilidadeDefensiva(0);
                        log += p1->nome() + " recuperou " + std::to_string(cura) +
                               " de vida (HP: " + std::to_string(p1->vida()) + ")\n";
                    } else {
                        int aumento = p1->habilidadeDefensiva(0);
                        log += p1->nome() + " aumentou sua forca em +" +
                               std::to_string(aumento) + "!!\n";
                    }
                }

                ganhador = Verificar_Ganhador();
                if (ganhador == 1) {
                    log += "Os bonzinhos venceram!\n";
                    return log;
                }
                if (ganhador == 0) {
                    log += "Os inimigos venceram!\n";
                    return log;
                }
            }
        }
    }

    if (ganhador == -1) {
        log += "Empate por exaustao apos " + std::to_string(MAX_RODADAS) + " rodadas!\n";
    }

    return log;
}

int Combate::Verificar_Ganhador() const {
    int herois_vivos = 0;
    int inimigos_vivos = 0;

    for (const auto& p : combatentes_) {
        if (p->vida() > 0) {
            if (p->heroico()) {
                ++herois_vivos;
            } else {
                ++inimigos_vivos;
            }
        }
    }

    if (herois_vivos == 0) {
        return 0;
    }
    if (inimigos_vivos == 0) {
        return 1;
    }
    return -1;
}