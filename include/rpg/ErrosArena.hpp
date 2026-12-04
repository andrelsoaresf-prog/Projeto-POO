#ifndef RPG_ERROS_ARENA_HPP
#define RPG_ERROS_ARENA_HPP

#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

class ErroArena : public std::runtime_error {
public:
    explicit ErroArena(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class ErroFichaInvalida final : public ErroArena {
    int codigo_motivo_;
    int valor_informado_;

public:
    ErroFichaInvalida(const std::string& mensagem, int codigo_motivo, int valor_informado)
        : ErroArena(mensagem),
          codigo_motivo_(codigo_motivo),
          valor_informado_(valor_informado) {}

    [[nodiscard]] int codigo_motivo() const noexcept { return codigo_motivo_; }
    [[nodiscard]] int valor_informado() const noexcept { return valor_informado_; }
};

class ErroCombatenteAusente final : public ErroArena {
    std::size_t indice_tentado_;
    std::size_t total_disponivel_;

public:
    ErroCombatenteAusente(const std::string& mensagem, std::size_t indice_tentado, std::size_t total_disponivel)
        : ErroArena(mensagem),
          indice_tentado_(indice_tentado),
          total_disponivel_(total_disponivel) {}

    [[nodiscard]] std::size_t indice_tentado() const noexcept { return indice_tentado_; }
    [[nodiscard]] std::size_t total_disponivel() const noexcept { return total_disponivel_; }
};

enum class MotivoRecusa {
    NomeVazio,
    VidaNaoPositiva,
    ManaNegativa,
    NivelForaDoLimite
};

[[nodiscard]] constexpr std::string_view descrever(MotivoRecusa motivo) noexcept {
    switch (motivo) {
        case MotivoRecusa::NomeVazio:
            return "nome do combatente nao pode ser vazio";
        case MotivoRecusa::VidaNaoPositiva:
            return "pontos de vida devem ser maiores que zero";
        case MotivoRecusa::ManaNegativa:
            return "pontos de mana nao podem ser negativos";
        case MotivoRecusa::NivelForaDoLimite:
            return "nivel inicial deve estar entre 1 e 20";
    }
    return "motivo desconhecido";
}

struct FichaCombatente {
    std::string nome;
    int vida;
    int mana;
    int nivel;
};

[[nodiscard]] inline std::variant<FichaCombatente, MotivoRecusa>
interpretarFicha(std::string_view nome, int vida, int mana, int nivel) {
    if (nome.empty()) {
        return MotivoRecusa::NomeVazio;
    }
    if (vida <= 0) {
        return MotivoRecusa::VidaNaoPositiva;
    }
    if (mana < 0) {
        return MotivoRecusa::ManaNegativa;
    }
    if (nivel < 1 || nivel > 20) {
        return MotivoRecusa::NivelForaDoLimite;
    }
    return FichaCombatente{std::string(nome), vida, mana, nivel};
}

[[nodiscard]] inline FichaCombatente
exigirFicha(std::string_view nome, int vida, int mana, int nivel) {
    auto resultado = interpretarFicha(nome, vida, mana, nivel);
    if (std::holds_alternative<MotivoRecusa>(resultado)) {
        MotivoRecusa motivo = std::get<MotivoRecusa>(resultado);
        int valor_ruim = (motivo == MotivoRecusa::VidaNaoPositiva) ? vida
                       : (motivo == MotivoRecusa::ManaNegativa)    ? mana
                       : (motivo == MotivoRecusa::NivelForaDoLimite) ? nivel
                                                                    : 0;
        throw ErroFichaInvalida(
            std::string("Ficha recusada: ") + std::string(descrever(motivo)),
            static_cast<int>(motivo),
            valor_ruim);
    }
    return std::get<FichaCombatente>(resultado);
}

#endif