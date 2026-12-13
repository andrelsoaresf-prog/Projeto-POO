#ifndef RPG_JANELA_ARENA_HPP
#define RPG_JANELA_ARENA_HPP

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

class JanelaArena : public QWidget {
    Q_OBJECT

private:
    QLabel* labelTitulo_ = nullptr;
    QLineEdit* campoNome_ = nullptr;
    QPushButton* botaoInscrever_ = nullptr;
    QListWidget* listaCombatentes_ = nullptr;
    QLabel* labelStatus_ = nullptr;

private slots:
    void aoClicarInscrever();

public:
    explicit JanelaArena(QWidget* parent = nullptr);
};

#endif