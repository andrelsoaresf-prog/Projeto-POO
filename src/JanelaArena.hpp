#ifndef RPG_JANELA_ARENA_HPP
#define RPG_JANELA_ARENA_HPP

#include "rpg/rpg.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <memory>
#include <string>

class JanelaArena : public QWidget, public Relatavel {
    Q_OBJECT

private:
    RegistroDeArena<std::unique_ptr<Personagem>> arena_;

    QLabel* labelTitulo_ = nullptr;
    QLineEdit* campoNome_ = nullptr;
    QLineEdit* campoVida_ = nullptr;
    QLineEdit* campoMana_ = nullptr;
    QLineEdit* campoNivel_ = nullptr;
    QPushButton* botaoInscrever_ = nullptr;

    QListWidget* listaCombatentes_ = nullptr;

    QLineEdit* campoIndiceConsulta_ = nullptr;
    QPushButton* botaoConsultar_ = nullptr;
    QPushButton* botaoSimular_ = nullptr;

    QLabel* labelStatus_ = nullptr;

    void atualizarListaVisual();

private slots:
    void aoClicarInscrever();
    void aoClicarConsultar();
    void aoClicarSimular();

public:
    explicit JanelaArena(QWidget* parent = nullptr);

    [[nodiscard]] std::string relatarEstado() const override;
};

#endif