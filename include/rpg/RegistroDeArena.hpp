#ifndef RPG_REGISTRO_DE_ARENA_HPP
#define RPG_REGISTRO_DE_ARENA_HPP

#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include "rpg/ErrosArena.hpp"
#include <optional>

template <typename T>
class RegistroDeArena : private std::vector<T> {
    static_assert(!std::is_reference_v<T>,
                  "RegistroDeArena nao aceita referencias: o registro deve deter a posse dos elementos.");
    static_assert(std::is_move_constructible_v<T>,
                  "RegistroDeArena exige um tipo T movel para realocar elementos na arena sem copias.");

    using Base = std::vector<T>;

public:
    RegistroDeArena() = default;

    using Base::begin;
    using Base::empty;
    using Base::end;
    using Base::size;

    RegistroDeArena& operator+=(T item) {
        Base::push_back(std::move(item));
        return *this;
    }

    [[nodiscard]] std::string resumoGeral() const {
        if (empty()) {
            return "Registro vazio.\n";
        }

        std::string saida;
        for (const auto& item : *this) {
            if constexpr (std::is_same_v<T, std::string>) {
                saida += "- Evento: " + item + "\n";
            } else {
                saida += "- Combatente: " + item->nome() +
                         " (HP: " + std::to_string(item->vida()) + ")\n";
            }
        }
        return saida;
    }

    std::string simularRodada() {
        if constexpr (std::is_same_v<T, std::string>) {
            return resumoGeral();
        } else {
            if (size() < 2) {
                return "Combatentes insuficientes para iniciar a rodada.\n";
            }

            std::string log = "--- Inicio da Rodada ---\n";
            for (std::size_t i = 0; i < size(); ++i) {
                auto& atacante = *(*this)[i];
                if (atacante.vida() <= 0) {
                    continue;
                }

                std::size_t indice_alvo = (i + 1) % size();
                auto& alvo = *(*this)[indice_alvo];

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
    }

    [[nodiscard]] std::optional<std::string> buscarResumoPorNome(const std::string& nome_alvo) const {
        if constexpr (std::is_same_v<T, std::string>) {
            for (const auto& evento : *this) {
                if (evento.find(nome_alvo) != std::string::npos) {
                    return evento;
                }
            }
            return std::nullopt;
        } else {
            for (const auto& combatente : *this) {
                if (combatente && combatente->nome() == nome_alvo) {
                    return combatente->ficha();
                }
            }
            return std::nullopt;
        }
    }

    [[nodiscard]] const T& consultarPosicao(std::size_t indice) const {
        if (indice >= size()) {
            throw ErroCombatenteAusente(
                "Indice de combatente fora dos limites da arena",
                indice,
                size());
        }
        return (*this)[indice];
    }
};

#endif