#include "JanelaArena.hpp"
#include <QMessageBox>

JanelaArena::JanelaArena(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Arena RPG - Qt (Unidade III)");
    resize(1000, 800);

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
        QLineEdit, QComboBox {
            background-color: #1e293b;
            color: #f8fafc;
            border: 1px solid #3b82f6;
            border-radius: 6px;
            padding: 6px 10px;
        }
        QLineEdit:focus, QComboBox:focus {
            border: 2px solid #60a5fa;
            background-color: #243249;
        }
        QComboBox::drop-down {
            border: none;
            padding-right: 8px;
        }
        QComboBox QAbstractItemView {
            background-color: #1e293b;
            color: #f8fafc;
            selection-background-color: #2563eb;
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
    layoutPrincipal->setSpacing(10);
    layoutPrincipal->setContentsMargins(16, 16, 16, 16);

    labelTitulo_ = new QLabel("=== ARENA DE COMBATE RPG ===", this);
    layoutPrincipal->addWidget(labelTitulo_);

    auto* layoutLinha1 = new QHBoxLayout();

    comboClasse_ = new QComboBox(this);
    comboClasse_->addItem("Guerreiro");
    comboClasse_->addItem("Mago");
    comboClasse_->addItem("Inimigo");

    campoNome_ = new QLineEdit(this);
    campoNome_->setPlaceholderText("Nome do combatente...");

    comboArma_ = new QComboBox(this);
    comboArma_->addItem("Espada Longa (+10 dano)", 10);
    comboArma_->addItem("Cajado Arcano (+12 dano)", 15);
    comboArma_->addItem("Varinha Mágica (+10 dano)", 10);
    comboArma_->addItem("Machado de Guerra (+12 dano)", 12);
    comboArma_->addItem("Adaga Sombria (+5 dano)", 5);
    comboArma_->addItem("Grimorio Antigo (+15 dano)", 15);
    comboArma_->addItem("Tridente (+12 dano)", 12);
    comboArma_->addItem("Espada Curta (+8 dano)", 8);
    comboArma_->addItem("Katana (+10 dano)", 10);
    comboArma_->addItem("Katana Amaldiçoada (+15 dano)", 15);
    comboArma_->addItem("Machadinha (+6 dano)", 6);
    comboArma_->addItem("Lança (+8 dano)", 8);


    layoutLinha1->addWidget(comboClasse_);
    layoutLinha1->addWidget(campoNome_);
    layoutLinha1->addWidget(comboArma_);
    layoutPrincipal->addLayout(layoutLinha1);

    auto* layoutLinha2 = new QHBoxLayout();

    campoVida_ = new QLineEdit(this);
    campoVida_->setPlaceholderText("Vida base (ex: 100)");

    campoMana_ = new QLineEdit(this);
    campoMana_->setPlaceholderText("Mana base (ex: 50)");

    campoNivel_ = new QLineEdit(this);
    campoNivel_->setPlaceholderText("Nivel (1 a 20)");

    botaoInscrever_ = new QPushButton("Inscrever na Arena", this);

    layoutLinha2->addWidget(campoVida_);
    layoutLinha2->addWidget(campoMana_);
    layoutLinha2->addWidget(campoNivel_);
    layoutLinha2->addWidget(botaoInscrever_);
    layoutPrincipal->addLayout(layoutLinha2);

    listaCombatentes_ = new QListWidget(this);
    layoutPrincipal->addWidget(listaCombatentes_);

    auto* layoutAcoes = new QHBoxLayout();

    campoIndiceConsulta_ = new QLineEdit(this);
    campoIndiceConsulta_->setPlaceholderText("Indice (ex: 0 ou 99)");

    botaoConsultar_ = new QPushButton("Consultar Posicao", this);
    botaoRodada_ = new QPushButton("Rodada Simples", this);
    botaoCombateCompleto_ = new QPushButton("Batalha Mortal (Combate)", this);

    layoutAcoes->addWidget(campoIndiceConsulta_);
    layoutAcoes->addWidget(botaoConsultar_);
    layoutAcoes->addWidget(botaoRodada_);
    layoutAcoes->addWidget(botaoCombateCompleto_);
    layoutPrincipal->addLayout(layoutAcoes);

    labelStatus_ = new QLabel(QString::fromStdString(relatarEstado()), this);
    layoutPrincipal->addWidget(labelStatus_);

    connect(botaoInscrever_, &QPushButton::clicked, this, &JanelaArena::aoClicarInscrever);
    connect(campoNivel_, &QLineEdit::returnPressed, this, &JanelaArena::aoClicarInscrever);
    connect(botaoConsultar_, &QPushButton::clicked, this, &JanelaArena::aoClicarConsultar);
    connect(botaoRodada_, &QPushButton::clicked, this, &JanelaArena::aoClicarRodada);
    connect(botaoCombateCompleto_, &QPushButton::clicked, this, &JanelaArena::aoClicarCombateCompleto);
}

void JanelaArena::atualizarListaVisual() {
    listaCombatentes_->clear();
    std::size_t i = 0;
    for (const auto& combatente : arena_) {
        if (combatente) {
            const std::string tag = combatente->heroico() ? "[Heroi] " : "[Inimigo] ";
            const std::string linha = "#" + std::to_string(i) + " " + tag + combatente->ficha();
            listaCombatentes_->addItem(QString::fromStdString(linha));
        }
        ++i;
    }
}

void JanelaArena::aoClicarInscrever() {
    const std::string nome = campoNome_->text().trimmed().toStdString();
    const std::string classeEscolhida = comboClasse_->currentText().toStdString();

    const int danoArma = comboArma_->currentData().toInt();
    const std::string nomeArma = comboArma_->currentText().toStdString();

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
    Arma armaEscolhida(nomeArma, danoArma);

    if (classeEscolhida == "Mago") {
        arena_ += std::make_unique<Mago>(ficha.vida, ficha.mana, ficha.nome, armaEscolhida, ficha.nivel);
    } else if (classeEscolhida == "Inimigo") {
        arena_ += std::make_unique<Inimigo>(ficha.vida, ficha.mana, ficha.nome, armaEscolhida, ficha.nivel);
    } else {
        arena_ += std::make_unique<Guerreiro>(ficha.vida, ficha.mana, ficha.nome, armaEscolhida, ficha.nivel);
    }

    historicoInscritos_.push_back(RegistroVisual{
        classeEscolhida, ficha.nome, ficha.vida, ficha.mana, ficha.nivel, nomeArma, danoArma
    });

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

void JanelaArena::aoClicarRodada() {
    const std::string log = arena_.simularRodada();
    atualizarListaVisual();
    QMessageBox::information(this, "Rodada Simples (RegistroDeArena)", QString::fromStdString(log));
    labelStatus_->setText(QString::fromStdString(relatarEstado()));
}

void JanelaArena::aoClicarCombateCompleto() {
    if (historicoInscritos_.size() < 2) {
        QMessageBox::warning(this, "Arena vazia", "Inscreva pelo menos 1 Heroi e 1 Inimigo para iniciar o Combate!");
        return;
    }

    Combate batalha;
    for (const auto& reg : historicoInscritos_) {
        Arma arma(reg.nomeArma, reg.danoArma);
        if (reg.classe == "Mago") {
            batalha.Adicionar_Combatente(std::make_unique<Mago>(reg.vidaBase, reg.manaBase, reg.nome, arma, reg.nivel));
        } else if (reg.classe == "Inimigo") {
            batalha.Adicionar_Combatente(std::make_unique<Inimigo>(reg.vidaBase, reg.manaBase, reg.nome, arma, reg.nivel));
        } else {
            batalha.Adicionar_Combatente(std::make_unique<Guerreiro>(reg.vidaBase, reg.manaBase, reg.nome, arma, reg.nivel));
        }
    }

    const std::string resultadoBatalha = batalha.Comecar_Combate();
    QMessageBox::information(this, "Resultado da Batalha Mortal", QString::fromStdString(resultadoBatalha));
}

std::string JanelaArena::relatarEstado() const {
    return "Arena ativa | Combatentes inscritos: " + std::to_string(arena_.size());
}