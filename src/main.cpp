#include "rpg/rpg.hpp"
#include "rpg/contrato.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace rpg {
int total_vivos_crtp() noexcept {
    return Mago::vivos() + Guerreiro::vivos() + Inimigo::vivos();
}
} 

class PlacarTerminal : public Relatavel {
    const RegistroDeArena<std::unique_ptr<Personagem>>& arena_;

public:
    explicit PlacarTerminal(const RegistroDeArena<std::unique_ptr<Personagem>>& a)
        : arena_(a) {}

    [[nodiscard]] std::string relatarEstado() const override {
        return "Terminal ativo | Combatentes inscritos na arena: " + std::to_string(arena_.size());
    }
};

int main() {
    {
        std::cout << "=== 1. o acervo polimorfico ===\n";
        std::vector<std::unique_ptr<Personagem>> acervo;
        acervo.push_back(std::make_unique<Mago>(100, 80, "Merlin", Arma("Varinha", 35), 1));
        acervo.push_back(std::make_unique<Guerreiro>(150, 40, "Arthur", Arma("Espada", 25), 1, 70));
        acervo.push_back(std::make_unique<Inimigo>(120, 50, "Malakor", Arma("Bastão", 20), 1));

        for (const auto& p : acervo) {
            std::cout << p->ficha() << "\n";
        }

        std::cout << "\n=== 2. os operadores ===\n";
        for (const auto& p : acervo) {
            std::cout << *p << "\n";
        }

        RegistroDeArena<std::unique_ptr<Personagem>> arena;
        arena += std::make_unique<Mago>(90, 60, "Morgana", Arma("Cajado", 30), 1);
        arena += std::make_unique<Guerreiro>(140, 30, "Lancelot", Arma("Espada longa", 22), 1, 60);
        arena += std::make_unique<Inimigo>(110, 40, "Goblin Rei", Arma("Clava", 25), 1);
        arena += std::make_unique<Mago>(95, 70, "Wanda", Arma("Grimório", 40), 1);

        PlacarTerminal placar(arena);
        std::cout << placar.relatarEstado() << "\n";
        std::cout << arena.simularRodada();

        std::cout << "\n=== 3. os contadores ===\n";
        std::cout << "dentro do escopo:\n";
        std::cout << "vivos=" << rpg::total_vivos_crtp()
                  << " criados=" << (Mago::criados() + Guerreiro::criados() + Inimigo::criados())
                  << "\n";

        std::cout << "\n=== 4. os templates ===\n";
        std::cout << "[Instancia 1 - Combatentes]:\n" << arena.resumoGeral();

        RegistroDeArena<std::string> diario;
        diario += "Abertura dos portoes da arena";
        diario += "Rodada 1 concluida sem baixas";
        std::cout << "[Instancia 2 - Diario de Eventos]:\n" << diario.resumoGeral();

        std::cout << "CRTP Mago: vivos=" << Mago::vivos() << " criados=" << Mago::criados() << "\n";
        std::cout << "CRTP Guerreiro: vivos=" << Guerreiro::vivos() << " criados=" << Guerreiro::criados() << "\n";
        std::cout << "CRTP Inimigo: vivos=" << Inimigo::vivos() << " criados=" << Inimigo::criados() << "\n";

        std::cout << "\n=== 5. os erros ===\n";
        auto testar_ficha = [](std::string_view nome, int vida, int mana, int nivel) {
            auto res = interpretarFicha(nome, vida, mana, nivel);
            if (std::holds_alternative<FichaCombatente>(res)) {
                const auto& f = std::get<FichaCombatente>(res);
                std::cout << "[E3 OK] " << f.nome << " (HP=" << f.vida
                          << ", MP=" << f.mana << ", Nv=" << f.nivel << ")\n";
            } else {
                std::cout << "[E3 RECUSA] " << descrever(std::get<MotivoRecusa>(res)) << "\n";
            }
        };

        testar_ficha("Gandalf", 120, 90, 10);
        testar_ficha("", 100, 50, 5);
        testar_ficha("Orque", 0, 20, 3);
        testar_ficha("Elfo", 80, -10, 4);

        auto busca_inexistente = arena.buscarResumoPorNome("Sauron");
        std::cout << "[E2 OPTIONAL] Busca por 'Sauron': "
                  << (busca_inexistente.has_value() ? *busca_inexistente : "nullopt (nao encontrado)")
                  << "\n";

        std::cout << "[E4 PAR DE PROMESSAS - entrada nivel=99]:\n";
        auto promessa_resposta = interpretarFicha("Boromir", 130, 20, 99);
        if (std::holds_alternative<MotivoRecusa>(promessa_resposta)) {
            std::cout << "  interpretarFicha -> recusou: "
                      << descrever(std::get<MotivoRecusa>(promessa_resposta)) << "\n";
        }

        try {
            [[maybe_unused]] auto ficha = exigirFicha("Boromir", 130, 20, 99);
        } catch (const ErroFichaInvalida& e) {
            std::cout << "  exigirFicha -> lancou ErroFichaInvalida: " << e.what()
                      << " (codigo=" << e.codigo_motivo()
                      << ", valor=" << e.valor_informado() << ")\n";
        }

        try {
            [[maybe_unused]] const auto& p = arena.consultarPosicao(99);
        } catch (const ErroCombatenteAusente& e) {
            std::cout << "[E1 ACESSO] ErroCombatenteAusente: " << e.what()
                      << " (indice=" << e.indice_tentado()
                      << ", total=" << e.total_disponivel() << ")\n";
        }

        std::cout << "\n=== 6. o combate completo ===\n";
        std::vector<std::unique_ptr<Personagem>> participantes_finais;
        participantes_finais.push_back(std::make_unique<Guerreiro>(140, 50, "Aragorn", Arma("Anduril", 30), 1, 65));
        participantes_finais.push_back(std::make_unique<Mago>(95, 80, "Gandalf", Arma("Cajado Branco", 35), 1));
        participantes_finais.push_back(std::make_unique<Inimigo>(160, 60, "Balrog", Arma("Chicote de Fogo", 28), 1));
        participantes_finais.push_back(std::make_unique<Inimigo>(110, 40, "Uruk-hai", Arma("Cimitarra", 22), 1));

        Combate batalha_final;
        for (const auto& p : participantes_finais) {
            batalha_final.Adicionar_Combatente(p.get());
        }

        std::cout << batalha_final.Comecar_Combate();
    }

    std::cout << "depois do escopo:\n";
    std::cout << "vivos=" << rpg::total_vivos_crtp() << "\n";
    std::cout << "vivos=" << rpg::total_vivos_crtp() << "\n";

    return 0;
}