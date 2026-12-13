#ifndef RPG_JANELA_ARENA_HPP
#define RPG_JANELA_ARENA_HPP

#include "rpg/rpg.hpp"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <memory>
#include <string>
#include <vector>

class JanelaArena : public QWidget, public Relatavel {
    Q_OBJECT

private:

    struct RegistroVisual {
        std::string classe;
        std::string nome;
        int vidaBase;
        int manaBase;
        int nivel;
        std::string nomeArma;
        int danoArma;
    };

    RegistroDeArena<std::unique_ptr<Personagem>> arena_;
    std::vector<RegistroVisual> historicoInscritos_;

    QLabel* labelTitulo_ = nullptr;
    QComboBox* comboClasse_ = nullptr;
    QLineEdit* campoNome_ = nullptr;
    QLineEdit* campoVida_ = nullptr;
    QLineEdit* campoMana_ = nullptr;
    QLineEdit* campoNivel_ = nullptr;
    QComboBox* comboArma_ = nullptr;
    QPushButton* botaoInscrever_ = nullptr;

    QListWidget* listaCombatentes_ = nullptr;

    QLineEdit* campoIndiceConsulta_ = nullptr;
    QPushButton* botaoConsultar_ = nullptr;
    QPushButton* botaoRodada_ = nullptr;
    QPushButton* botaoCombateCompleto_ = nullptr;

    QLabel* labelStatus_ = nullptr;

    void atualizarListaVisual();

private slots:
    void aoClicarInscrever();
    void aoClicarConsultar();
    void aoClicarRodada();
    void aoClicarCombateCompleto();

public:
    explicit JanelaArena(QWidget* parent = nullptr);

    [[nodiscard]] std::string relatarEstado() const override;
};

#endif