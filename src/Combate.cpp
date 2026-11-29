#include "rpg/Combate.hpp"
#include <utility>

Combate& Combate::operator+=(std::unique_ptr<Personagem> combatente) {
    if (combatente) {
        push_back(std::move(combatente));
    }
    return *this;
}

std::string Combate::simularRodada() {
    if (size() < 2) {
        return "Combatentes insuficientes para iniciar a rodada.\n";
    }

    std::string log = "--- Inicio da Rodada ---\n";

    // Cada combatente age de forma puramente polimórfica contra o próximo da lista
    for (std::size_t i = 0; i < size(); ++i) {
        Personagem& atacante = *(*this)[i];
        if (atacante.vida() <= 0) {
            continue;
        }

        std::size_t indice_alvo = (i + 1) % size();
        Personagem& alvo = *(*this)[indice_alvo];

        int cura = atacante.habilidadeDefensiva(0);
        int dano = atacante.habilidadeOfensiva(0);
        alvo.recebe_dano(dano);

        log += atacante.nome() + " recuperou " + std::to_string(cura) +
               " de vida e causou " + std::to_string(dano) +
               " de dano em " + alvo.nome() +
               " (HP restante do alvo: " + std::to_string(alvo.vida()) + ")\n";
    }

    return log;
}