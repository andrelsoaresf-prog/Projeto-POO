#include "JanelaArena.hpp"
#include <QMessageBox>

JanelaArena::JanelaArena(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Arena RPG - Qt (Unidade III)");
    resize(720, 480);

    setStyleSheet(R"(
        QWidget {
            background-color: #0f172a;
            color: #e2e8f0;
            font-family: "Ubuntu", "Segoe UI", sans-serif;
            font-size: 14px;
        }
        QLabel {
            color: #93c5fd;
            font-weight: bold;
            padding: 4px 0px;
        }
        QLineEdit {
            background-color: #1e293b;
            color: #f8fafc;
            border: 1px solid #3b82f6;
            border-radius: 6px;
            padding: 6px 10px;
        }
        QLineEdit:focus {
            border: 2px solid #60a5fa;
            background-color: #243249;
        }
        QPushButton {
            background-color: #2563eb;
            color: #ffffff;
            border: none;
            border-radius: 6px;
            padding: 7px 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #3b82f6;
        }
        QPushButton:pressed {
            background-color: #1d4ed8;
        }
        QListWidget {
            background-color: #1e293b;
            color: #f1f5f9;
            border: 1px solid #334155;
            border-radius: 8px;
            padding: 6px;
        }
        QListWidget::item {
            padding: 6px;
            border-bottom: 1px solid #334155;
        }
        QListWidget::item:selected {
            background-color: #1d4ed8;
            color: #ffffff;
            border-radius: 4px;
        }
        QMessageBox {
            background-color: #0f172a;
        }
    )");

    auto* layoutPrincipal = new QVBoxLayout(this);

    labelTitulo_ = new QLabel("=== ARENA DE COMBATE RPG ===", this);
    layoutPrincipal->addWidget(labelTitulo_);

    auto* layoutCadastro = new QHBoxLayout();

    campoNome_ = new QLineEdit(this);
    campoNome_->setPlaceholderText("Nome (ex: Aragorn)");

    campoVida_ = new QLineEdit(this);
    campoVida_->setPlaceholderText("Vida (ex: 120)");

    campoMana_ = new QLineEdit(this);
    campoMana_->setPlaceholderText("Mana (ex: 50)");

    campoNivel_ = new QLineEdit(this);
    campoNivel_->setPlaceholderText("Nivel (1-20)");

    botaoInscrever_ = new QPushButton("Inscrever", this);

    layoutCadastro->addWidget(campoNome_);
    layoutCadastro->addWidget(campoVida_);
    layoutCadastro->addWidget(campoMana_);
    layoutCadastro->addWidget(campoNivel_);
    layoutCadastro->addWidget(botaoInscrever_);

    layoutPrincipal->addLayout(layoutCadastro);

    listaCombatentes_ = new QListWidget(this);
    layoutPrincipal->addWidget(listaCombatentes_);

    auto* layoutAcoes = new QHBoxLayout();

    campoIndiceConsulta_ = new QLineEdit(this);
    campoIndiceConsulta_->setPlaceholderText("Indice para consultar (ex: 0 ou 99)");

    botaoConsultar_ = new QPushButton("Consultar Posicao", this);
    botaoSimular_ = new QPushButton("Simular Rodada", this);

    layoutAcoes->addWidget(campoIndiceConsulta_);
    layoutAcoes->addWidget(botaoConsultar_);
    layoutAcoes->addWidget(botaoSimular_);

    layoutPrincipal->addLayout(layoutAcoes);

    labelStatus_ = new QLabel(QString::fromStdString(relatarEstado()), this);
    layoutPrincipal->addWidget(labelStatus_);

    // Ligações modernas (Signals & Slots)
    connect(botaoInscrever_, &QPushButton::clicked, this, &JanelaArena::aoClicarInscrever);
    connect(campoNivel_, &QLineEdit::returnPressed, this, &JanelaArena::aoClicarInscrever);
    connect(botaoConsultar_, &QPushButton::clicked, this, &JanelaArena::aoClicarConsultar);
    connect(botaoSimular_, &QPushButton::clicked, this, &JanelaArena::aoClicarSimular);
}

void JanelaArena::atualizarListaVisual() {
    listaCombatentes_->clear();
    for (const auto& combatente : arena_) {
        if (combatente) {
            listaCombatentes_->addItem(QString::fromStdString(combatente->ficha()));
        }
    }
}

void JanelaArena::aoClicarInscrever() {
    const std::string nome = campoNome_->text().trimmed().toStdString();

    bool okVida = false;
    bool okMana = false;
    bool okNivel = false;
    const int vida = campoVida_->text().toInt(&okVida);
    const int mana = campoMana_->text().toInt(&okMana);
    const int nivel = campoNivel_->text().toInt(&okNivel);

    if (!okVida || !okMana || !okNivel) {
        QMessageBox::warning(this, "Formato invalido", "Vida, Mana e Nivel devem ser numeros inteiros.");
        labelStatus_->setText("Status: erro de conversao numerica na entrada.");
        return;
    }

    auto resultado = interpretarFicha(nome, vida, mana, nivel);

    if (std::holds_alternative<MotivoRecusa>(resultado)) {
        const MotivoRecusa motivo = std::get<MotivoRecusa>(resultado);
        const std::string_view textoMotivo = descrever(motivo);
        labelStatus_->setText("Recusado: " + QString::fromUtf8(textoMotivo.data(), static_cast<qsizetype>(textoMotivo.size())));
        return;
    }

    const auto& ficha = std::get<FichaCombatente>(resultado);

    if (ficha.nivel % 2 == 0) {
        arena_ += std::make_unique<Mago>(ficha.vida, ficha.mana, ficha.nome, Arma("Cajado Arcano", 25));
    } else {
        arena_ += std::make_unique<Guerreiro>(ficha.vida, ficha.mana, ficha.nome, Arma("Espada Longa", 20), 50);
    }

    atualizarListaVisual();

    campoNome_->clear();
    campoVida_->clear();
    campoMana_->clear();
    campoNivel_->clear();
    campoNome_->setFocus();

    labelStatus_->setText(QString::fromStdString(relatarEstado()));
}

void JanelaArena::aoClicarConsultar() {
    bool okIndice = false;
    const int indiceDigitado = campoIndiceConsulta_->text().toInt(&okIndice);

    if (!okIndice || indiceDigitado < 0) {
        QMessageBox::warning(this, "Indice invalido", "Digite um numero inteiro nao negativo para o indice.");
        return;
    }

    try {
        const auto& combatente = arena_.consultarPosicao(static_cast<std::size_t>(indiceDigitado));
        labelStatus_->setText("Consulta [" + QString::number(indiceDigitado) + "]: " +
                              QString::fromStdString(combatente->ficha()));
    } catch (const ErroCombatenteAusente& e) {
        const QString detalhes = QString::fromStdString(e.what()) +
                                 "\n\nIndice tentado: " + QString::number(e.indice_tentado()) +
                                 "\nTotal disponivel na arena: " + QString::number(e.total_disponivel());
        QMessageBox::critical(this, "ErroCombatenteAusente", detalhes);
        labelStatus_->setText("Excecao capturada ao consultar indice " + QString::number(e.indice_tentado()) + ".");
    }
}

void JanelaArena::aoClicarSimular() {
    const std::string log = arena_.simularRodada();
    atualizarListaVisual();
    QMessageBox::information(this, "Resultado da Rodada", QString::fromStdString(log));
    labelStatus_->setText(QString::fromStdString(relatarEstado()));
}

std::string JanelaArena::relatarEstado() const {
    return "Arena ativa | Combatentes inscritos: " + std::to_string(arena_.size());
}