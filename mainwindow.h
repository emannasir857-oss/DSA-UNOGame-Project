#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QScrollArea>
#include <QDialog>
#include <QComboBox>
#include <QTimer>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include "gameengine.h"

class CardButton : public QPushButton {
    Q_OBJECT
public:
    Card card;
    int handIndex;

    CardButton(Card c, int idx, QWidget* parent = nullptr)
        : QPushButton(parent), card(c), handIndex(idx)
    {
        setFixedSize(80, 120);
        setStyleSheet(buildStyle());
        setText(card.displayText());
        setFont(QFont("Arial Black", 11, QFont::Bold));

        auto* shadow = new QGraphicsDropShadowEffect(this);
        shadow->setBlurRadius(12);
        shadow->setOffset(3, 3);
        shadow->setColor(QColor(0,0,0,120));
        setGraphicsEffect(shadow);
    }

private:
    QString buildStyle() {
        QColor bg = card.qtColor();
        QString bgHex = bg.name();
        QString lighter = bg.lighter(130).name();
        return QString(R"(
            QPushButton {
                background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
                    stop:0 %1, stop:1 %2);
                color: white;
                border: 3px solid white;
                border-radius: 12px;
                font-weight: bold;
                font-size: 13px;
            }
            QPushButton:hover {
                border: 3px solid #FFD700;
                background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
                    stop:0 %2, stop:1 %1);
                margin-bottom: 8px;
            }
            QPushButton:pressed { margin-top: 4px; margin-bottom: 0px; }
        )").arg(bgHex, lighter);
    }
};

class WildDialog : public QDialog {
    Q_OBJECT
public:
    CardColor chosenColor = RED;

    WildDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Choose a Color");
        setFixedSize(320, 160);
        setStyleSheet("background:#1a1a2e;");

        auto* layout = new QVBoxLayout(this);
        auto* label = new QLabel("Pick a color for the Wild card:", this);
        label->setStyleSheet("color:white; font-size:14px; font-weight:bold;");
        label->setAlignment(Qt::AlignCenter);
        layout->addWidget(label);

        auto* row = new QHBoxLayout();
        struct { QString name; CardColor col; QString hex; } colors[] = {
            {"Red", RED, "#DC3232"},
            {"Yellow", YELLOW, "#F0BE28"},
            {"Green", GREEN, "#32AA50"},
            {"Blue", BLUE, "#3264DC"}
        };
        for (auto& c : colors) {
            auto* btn = new QPushButton(c.name, this);
            btn->setFixedSize(70, 50);
            btn->setStyleSheet(QString("QPushButton{background:%1;color:white;"
                "border-radius:8px;font-weight:bold;font-size:13px;}"
                "QPushButton:hover{border:3px solid white;}").arg(c.hex));
            CardColor col = c.col;
            connect(btn, &QPushButton::clicked, [this, col](){
                chosenColor = col; accept();
            });
            row->addWidget(btn);
        }
        layout->addLayout(row);
    }
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() {}

private slots:
    void onNewGame();
    void onCardPlayed(int handIndex);
    void onDrawCard();
    void onSortHand();
    void refreshUI();
    void onGameWon(const QString& winner);
    void processAITurns();

private:
    GameEngine* engine;
    QTimer* aiTimer;

    QWidget* centralWidget;
    QLabel* statusLabel;
    QLabel* topCardLabel;
    QLabel* drawPileLabel;
    QLabel* currentColorLabel;
    QScrollArea* handScroll;
    QWidget* handContainer;
    QHBoxLayout* handLayout;
    QPushButton* drawBtn;
    QPushButton* sortBtn;
    QPushButton* newGameBtn;

    QVector<QLabel*> opponentLabels;

    void setupUI();
    void setupOpponentArea(QVBoxLayout* mainLayout);
    QString cardStyleSheet(const Card& c);
    void showTopCard();
    void refreshHand();
    void refreshOpponents();
    bool isHumanTurn() const;
};

#endif
