#include "JanelaArena.hpp"
#include <QMessageBox>

JanelaArena::JanelaArena(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Arena RPG - Qt");
    resize(600, 420);

    auto* layoutPrincipal = new QVBoxLayout(this);

    labelTitulo_ = new QLabel("=== ARENA DE COMBATE RPG ===", this);
    layoutPrincipal->addWidget(labelTitulo_);

    auto* layoutFormulario = new QHBoxLayout();

    campoNome_ = new QLineEdit(this);
    campoNome_->setPlaceholderText("Digite o nome do combatente...");

    botaoInscrever_ = new QPushButton("Inscrever", this);

    layoutFormulario->addWidget(campoNome_);
    layoutFormulario->addWidget(botaoInscrever_);

    layoutPrincipal->addLayout(layoutFormulario);

    listaCombatentes_ = new QListWidget(this);
    labelStatus_ = new QLabel("Status: Pronto para inscrever combatentes.", this);

    layoutPrincipal->addWidget(listaCombatentes_);
    layoutPrincipal->addWidget(labelStatus_);

    connect(botaoInscrever_, &QPushButton::clicked, this, &JanelaArena::aoClicarInscrever);
    connect(campoNome_, &QLineEdit::returnPressed, this, &JanelaArena::aoClicarInscrever);
}

void JanelaArena::aoClicarInscrever() {
    const QString nomeDigitado = campoNome_->text().trimmed();

    if (nomeDigitado.isEmpty()) {
        QMessageBox::warning(this, "Entrada invalida", "O nome do combatente nao pode estar vazio!");
        labelStatus_->setText("Status: Erro - nome vazio recusado.");
        return;
    }

    listaCombatentes_->addItem(nomeDigitado);
    campoNome_->clear();
    campoNome_->setFocus();
    labelStatus_->setText("Status: '" + nomeDigitado + "' inscrito na lista.");
}