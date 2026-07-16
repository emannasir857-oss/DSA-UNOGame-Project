#include "mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QScrollBar>
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    engine = new GameEngine(this);
    aiTimer = new QTimer(this);
    aiTimer->setSingleShot(true);

    connect(engine, &GameEngine::gameStateChanged, this, &MainWindow::refreshUI);
    connect(engine, &GameEngine::gameWon, this, &MainWindow::onGameWon);
    connect(aiTimer, &QTimer::timeout, this, &MainWindow::processAITurns);

    setupUI();
    onNewGame();
}

void MainWindow::setupUI() {
    setWindowTitle("🃏 UNO — DSA Project");
    setMinimumSize(900, 700);
    setStyleSheet("QMainWindow { background: #0d1117; }");

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    auto* topBar = new QHBoxLayout();
    newGameBtn = new QPushButton("🔄 New Game", this);
    newGameBtn->setFixedHeight(38);
    newGameBtn->setStyleSheet(R"(
        QPushButton { background:#e74c3c; color:white; border-radius:8px;
            font-weight:bold; font-size:13px; padding:0 18px; }
        QPushButton:hover { background:#c0392b; }
    )");
    connect(newGameBtn, &QPushButton::clicked, this, &MainWindow::onNewGame);

    statusLabel = new QLabel("Welcome to UNO!", this);
    statusLabel->setStyleSheet("color:#ecf0f1; font-size:14px; font-weight:bold;");
    statusLabel->setAlignment(Qt::AlignCenter);

    auto* dsaLabel = new QLabel("DSA: Stack | Queue | Linked List | Sort | Search", this);
    dsaLabel->setStyleSheet("color:#7f8c8d; font-size:11px;");
    dsaLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    topBar->addWidget(newGameBtn);
    topBar->addWidget(statusLabel, 1);
    topBar->addWidget(dsaLabel);
    mainLayout->addLayout(topBar);

    setupOpponentArea(mainLayout);

    auto* centerRow = new QHBoxLayout();
    centerRow->setSpacing(30);

    auto* drawPileBox = new QVBoxLayout();
    auto* drawPileTitle = new QLabel("Draw Pile\n(Queue)", this);
    drawPileTitle->setStyleSheet("color:#95a5a6; font-size:11px;");
    drawPileTitle->setAlignment(Qt::AlignCenter);
    drawPileLabel = new QLabel("52", this);
    drawPileLabel->setFixedSize(80, 120);
    drawPileLabel->setAlignment(Qt::AlignCenter);
    drawPileLabel->setStyleSheet(R"(
        QLabel { background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #2c3e50,stop:1 #34495e);
            border:3px solid #7f8c8d; border-radius:12px;
            color:white; font-size:11px; font-weight:bold; }
    )");
    drawPileBox->addWidget(drawPileTitle);
    drawPileBox->addWidget(drawPileLabel);
    centerRow->addLayout(drawPileBox);

    auto* discardBox = new QVBoxLayout();
    auto* discardTitle = new QLabel("Discard Pile\n(Stack — Top)", this);
    discardTitle->setStyleSheet("color:#95a5a6; font-size:11px;");
    discardTitle->setAlignment(Qt::AlignCenter);
    topCardLabel = new QLabel("?", this);
    topCardLabel->setFixedSize(80, 120);
    topCardLabel->setAlignment(Qt::AlignCenter);
    topCardLabel->setStyleSheet("QLabel { background:#2c3e50; border:3px solid #7f8c8d;"
                                "border-radius:12px; color:white; font-weight:bold; font-size:14px; }");
    discardBox->addWidget(discardTitle);
    discardBox->addWidget(topCardLabel);
    centerRow->addLayout(discardBox);

    // Current color
    auto* colorBox = new QVBoxLayout();
    auto* colorTitle = new QLabel("Active Color", this);
    colorTitle->setStyleSheet("color:#95a5a6; font-size:11px;");
    colorTitle->setAlignment(Qt::AlignCenter);
    currentColorLabel = new QLabel("●", this);
    currentColorLabel->setFixedSize(60, 60);
    currentColorLabel->setAlignment(Qt::AlignCenter);
    currentColorLabel->setStyleSheet("color:white; font-size:36px;");
    colorBox->addWidget(colorTitle);
    colorBox->addWidget(currentColorLabel);
    centerRow->addLayout(colorBox);

    mainLayout->addLayout(centerRow);

    auto* actionRow = new QHBoxLayout();
    actionRow->setSpacing(10);

    drawBtn = new QPushButton("🃏 Draw Card", this);
    drawBtn->setFixedHeight(40);
    drawBtn->setStyleSheet(R"(
        QPushButton { background:#27ae60; color:white; border-radius:8px;
            font-weight:bold; font-size:13px; padding:0 20px; }
        QPushButton:hover { background:#219a52; }
        QPushButton:disabled { background:#555; color:#888; }
    )");
    connect(drawBtn, &QPushButton::clicked, this, &MainWindow::onDrawCard);

    sortBtn = new QPushButton("🔀 Sort Hand", this);
    sortBtn->setFixedHeight(40);
    sortBtn->setStyleSheet(R"(
        QPushButton { background:#8e44ad; color:white; border-radius:8px;
            font-weight:bold; font-size:13px; padding:0 20px; }
        QPushButton:hover { background:#732d91; }
        QPushButton:disabled { background:#555; color:#888; }
    )");
    connect(sortBtn, &QPushButton::clicked, this, &MainWindow::onSortHand);

    auto* dsaNote = new QLabel("Tip: Sort uses Insertion Sort on Linked List nodes", this);
    dsaNote->setStyleSheet("color:#7f8c8d; font-size:11px; font-style:italic;");

    actionRow->addWidget(drawBtn);
    actionRow->addWidget(sortBtn);
    actionRow->addWidget(dsaNote, 1);
    mainLayout->addLayout(actionRow);

    auto* handTitle = new QLabel("Your Hand (Linked List):", this);
    handTitle->setStyleSheet("color:#bdc3c7; font-size:12px; font-weight:bold;");
    mainLayout->addWidget(handTitle);

    handScroll = new QScrollArea(this);
    handScroll->setFixedHeight(145);
    handScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    handScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    handScroll->setStyleSheet("QScrollArea { background:#161b22; border:2px solid #30363d; border-radius:10px; }");

    handContainer = new QWidget();
    handContainer->setStyleSheet("background:transparent;");
    handLayout = new QHBoxLayout(handContainer);
    handLayout->setSpacing(6);
    handLayout->setContentsMargins(10, 8, 10, 8);
    handScroll->setWidget(handContainer);
    handScroll->setWidgetResizable(true);
    mainLayout->addWidget(handScroll);
}

void MainWindow::setupOpponentArea(QVBoxLayout* mainLayout) {
    auto* oppRow = new QHBoxLayout();
    oppRow->setSpacing(15);
    opponentLabels.clear();
    for (int i = 0; i < 3; i++) {
        auto* lbl = new QLabel("", this);
        lbl->setFixedHeight(60);
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setStyleSheet(R"(
            QLabel { background:#161b22; border:2px solid #30363d; border-radius:10px;
                color:#ecf0f1; font-size:13px; font-weight:bold; }
        )");
        opponentLabels.append(lbl);
        oppRow->addWidget(lbl);
    }
    mainLayout->addLayout(oppRow);
}

void MainWindow::onNewGame() {
    aiTimer->stop();

    bool ok;
    int numAI = QInputDialog::getInt(this, "New Game",
        "Number of AI opponents (1-3):", 2, 1, 3, 1, &ok);
    if (!ok) numAI = 2;

    QStringList names = {"You"};
    for (int i = 1; i <= numAI; i++) names.append("CPU " + QString::number(i));
    for (int i = 0; i < opponentLabels.size(); i++)
        opponentLabels[i]->setVisible(i < numAI);

    engine->startGame(names);
}

void MainWindow::onCardPlayed(int handIndex) {
    if (!isHumanTurn() || engine->gameOver) return;

    Player* p = engine->currentPlayer();
    Card chosen = p->hand.getAt(handIndex);

    CardColor wildColor = RED;
    if (chosen.value == WILD || chosen.value == WILD_DRAW_FOUR) {
        WildDialog dlg(this);
        if (dlg.exec() != QDialog::Accepted) return;
        wildColor = dlg.chosenColor;
    }

    if (!engine->playCard(handIndex, wildColor)) {
        QMessageBox::warning(this, "Invalid Move", "That card cannot be played on the current top card!");
    }
}

void MainWindow::onDrawCard() {
    if (!isHumanTurn() || engine->gameOver) return;
    engine->playerDrawCard();
}

void MainWindow::onSortHand() {
    if (!isHumanTurn() || engine->gameOver) return;
    engine->sortHumanHand();
}

void MainWindow::processAITurns() {
    if (engine->gameOver) return;
    if (isHumanTurn()) return;
    engine->doAITurn();
    // If still AI turn, schedule another
    if (!engine->gameOver && !isHumanTurn())
        aiTimer->start(900);
}

void MainWindow::refreshUI() {
    if (engine->players.isEmpty()) return;

    showTopCard();
    refreshHand();
    refreshOpponents();

    drawPileLabel->setText(QString("🃏\n%1 cards\n(Queue)").arg(engine->drawPileSize()));

    Player* cur = engine->currentPlayer();
    bool human = isHumanTurn();

    if (engine->gameOver) {
        statusLabel->setText("🏆 " + engine->winnerName + " wins!");
        drawBtn->setEnabled(false);
        sortBtn->setEnabled(false);
    } else {
        QString turnText = human ? "⬅ Your turn!" : cur->name + "'s turn...";
        if (engine->pendingDrawCount > 0 && human)
            turnText += QString("  ⚠ Draw %1 or stack!").arg(engine->pendingDrawCount);
        statusLabel->setText(turnText);
        drawBtn->setEnabled(human);
        sortBtn->setEnabled(human);
    }

    QString colorStyle = "font-size:40px; ";
    switch (engine->chosenWildColor) {
        case RED:    colorStyle += "color:#DC3232;"; break;
        case YELLOW: colorStyle += "color:#F0BE28;"; break;
        case GREEN:  colorStyle += "color:#32AA50;"; break;
        case BLUE:   colorStyle += "color:#3264DC;"; break;
        default:     colorStyle += "color:white;"; break;
    }
    currentColorLabel->setStyleSheet(colorStyle);

    if (!engine->gameOver && !isHumanTurn())
        aiTimer->start(900);
}

void MainWindow::showTopCard() {
    if (engine->discardPile.isEmpty()) return;
    Card top = engine->topCard();
    topCardLabel->setText(top.displayText());
    QColor bg = top.qtColor();
    topCardLabel->setStyleSheet(QString(R"(
        QLabel { background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 %1,stop:1 %2);
            border:3px solid white; border-radius:12px;
            color:white; font-weight:bold; font-size:14px; }
    )").arg(bg.name(), bg.lighter(130).name()));
}

void MainWindow::refreshHand() {
    // Clear existing card buttons
    QLayoutItem* item;
    while ((item = handLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    if (engine->players.isEmpty()) return;
    Player* human = engine->players[0];
    Card top = engine->discardPile.isEmpty() ? Card() : engine->topCard();

    CardNode* cur = human->hand.head;
    int idx = 0;
    while (cur) {
        bool canPlay = cur->data.canPlayOn(top, engine->chosenWildColor);
        auto* btn = new CardButton(cur->data, idx, handContainer);

        if (!isHumanTurn() || !canPlay || engine->gameOver)
            btn->setEnabled(false);

        connect(btn, &QPushButton::clicked, [this, idx](){
            onCardPlayed(idx);
        });
        handLayout->addWidget(btn);
        cur = cur->next;
        idx++;
    }
    handLayout->addStretch();
}

void MainWindow::refreshOpponents() {
    if (engine->players.size() < 2) return;

    for (int i = 1; i < engine->players.size() && (i-1) < opponentLabels.size(); i++) {
        Player* p = engine->players[i];
        bool isCurrent = (engine->currentPlayerIndex == i);
        QString border = isCurrent ? "3px solid #f39c12" : "2px solid #30363d";
        QString prefix = isCurrent ? "▶ " : "";

        opponentLabels[i-1]->setText(QString("%1%2\n🃏 %3 cards")
            .arg(prefix, p->name, QString::number(p->hand.size)));
        opponentLabels[i-1]->setStyleSheet(QString(R"(
            QLabel { background:#161b22; border:%1; border-radius:10px;
                color:%2; font-size:13px; font-weight:bold; }
        )").arg(border, isCurrent ? "#f39c12" : "#ecf0f1"));
    }
}

void MainWindow::onGameWon(const QString& winner) {
    aiTimer->stop();
    QMessageBox::information(this, "🏆 Game Over!",
        winner + " wins the game!\n\nClick OK to start a new game.");
    onNewGame();
}

bool MainWindow::isHumanTurn() const {
    if (engine->players.isEmpty()) return false;
    return engine->currentPlayerIndex == 0;
}
