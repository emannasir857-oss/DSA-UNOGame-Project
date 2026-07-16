#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include "card.h"
#include <QObject>
#include <QString>
#include <QVector>
#include <algorithm>
#include <random>
#include <stdexcept>

struct Player {
    QString name;
    HandList hand;
    bool isHuman;

    Player() : isHuman(false) {}
    Player(QString n, bool human) : name(n), isHuman(human) {}
};

class GameEngine : public QObject {
    Q_OBJECT

public:
    CardQueue drawPile;
    CardStack discardPile;

    QVector<Player*> players;
    int currentPlayerIndex;
    bool clockwise;
    CardColor chosenWildColor;
    bool gameOver;
    QString winnerName;
    int pendingDrawCount;

    explicit GameEngine(QObject* parent = nullptr)
        : QObject(parent), currentPlayerIndex(0), clockwise(true),
          chosenWildColor(RED), gameOver(false), pendingDrawCount(0) {}

    ~GameEngine() { qDeleteAll(players); }

    void buildDeck() {
        QVector<Card> deck;
        CardColor colors[] = {RED, YELLOW, GREEN, BLUE};
        for (CardColor col : colors) {
            deck.append(Card(col, ZERO));
            for (int v = ONE; v <= DRAW_TWO; v++) {
                deck.append(Card(col, (CardValue)v));
                deck.append(Card(col, (CardValue)v));
            }
        }
        for (int i = 0; i < 4; i++) {
            deck.append(Card(WILD_COLOR, WILD));
            deck.append(Card(WILD_COLOR, WILD_DRAW_FOUR));
        }
        std::mt19937 rng(std::random_device{}());
        std::shuffle(deck.begin(), deck.end(), rng);
        for (Card& c : deck) drawPile.enqueue(c);
    }

    void startGame(const QStringList& playerNames) {
        gameOver = false; winnerName = "";
        currentPlayerIndex = 0; clockwise = true;
        pendingDrawCount = 0; chosenWildColor = RED;

        qDeleteAll(players); players.clear();
        drawPile.clear(); discardPile.clear();

        buildDeck();

        for (int i = 0; i < playerNames.size(); i++)
            players.append(new Player(playerNames[i], i == 0));
        for (int i = 0; i < 7; i++)
            for (Player* p : players)
                p->hand.addCard(drawCard());

        Card first;
        do { first = drawCard(); } while (first.value > NINE);
        discardPile.push(first);

        emit gameStateChanged();
    }

    Card drawCard() {
        if (drawPile.isEmpty()) reshuffleDiscard();
        return drawPile.dequeue();
    }

    void reshuffleDiscard() {
        Card top = discardPile.pop();
        QVector<Card> temp;
        while (!discardPile.isEmpty()) temp.append(discardPile.pop());
        std::mt19937 rng(std::random_device{}());
        std::shuffle(temp.begin(), temp.end(), rng);
        for (Card& c : temp) drawPile.enqueue(c);
        discardPile.push(top);
    }

    Player* currentPlayer() { return players[currentPlayerIndex]; }

    bool playCard(int handIndex, CardColor wildChoice = RED) {
        Player* p = currentPlayer();
        Card top = discardPile.peek();

        Card chosen = p->hand.getAt(handIndex);
        if (!chosen.canPlayOn(top, chosenWildColor)) return false;

        p->hand.removeAt(handIndex);
        discardPile.push(chosen);

        if (chosen.value == WILD || chosen.value == WILD_DRAW_FOUR)
            chosenWildColor = wildChoice;
        else
            chosenWildColor = chosen.color;
        if (p->hand.size == 0) {
            gameOver = true;
            winnerName = p->name;
            emit gameStateChanged();
            emit gameWon(winnerName);
            return true;
        }

        applyCardEffect(chosen);
        emit gameStateChanged();
        return true;
    }

    void playerDrawCard() {
        if (pendingDrawCount > 0) {
            for (int i = 0; i < pendingDrawCount; i++)
                currentPlayer()->hand.addCard(drawCard());
            pendingDrawCount = 0;
            advanceTurn();
        } else {
            currentPlayer()->hand.addCard(drawCard());
            advanceTurn();
        }
        emit gameStateChanged();
    }

    void sortHumanHand() {
        currentPlayer()->hand.sortHand();
        emit gameStateChanged();
    }

    void applyCardEffect(const Card& c) {
        switch (c.value) {
            case SKIP:
                advanceTurn(); advanceTurn(); return;
            case REVERSE:
                clockwise = !clockwise;
                if (players.size() == 2) { advanceTurn(); advanceTurn(); return; }
                break;
            case DRAW_TWO:
                pendingDrawCount += 2;
                advanceTurn();
                if (!currentPlayer()->isHuman) {
                    playerDrawCard(); return;
                }
                return;
            case WILD_DRAW_FOUR:
                pendingDrawCount += 4;
                advanceTurn();
                if (!currentPlayer()->isHuman) {
                    playerDrawCard(); return;
                }
                return;
            default: break;
        }
        advanceTurn();
    }

    void advanceTurn() {
        int n = players.size();
        currentPlayerIndex = clockwise
            ? (currentPlayerIndex + 1) % n
            : (currentPlayerIndex - 1 + n) % n;
    }

    void doAITurn() {
        if (gameOver) return;
        Player* p = currentPlayer();
        Card top = discardPile.peek();

        int playIdx = p->hand.findPlayable(top, chosenWildColor);

        if (playIdx >= 0) {
            Card chosen = p->hand.getAt(playIdx);
            CardColor wildCol = RED;
            if (chosen.value == WILD || chosen.value == WILD_DRAW_FOUR) {
                int counts[4] = {0,0,0,0};
                CardNode* cur = p->hand.head;
                while (cur) {
                    if (cur->data.color < 4) counts[cur->data.color]++;
                    cur = cur->next;
                }
                wildCol = (CardColor)(std::max_element(counts, counts+4) - counts);
            }
            playCard(playIdx, wildCol);
        } else {
            playerDrawCard();
        }
    }

    Card topCard() const { return discardPile.peek(); }
    int drawPileSize() const { return drawPile.size; }

signals:
    void gameStateChanged();
    void gameWon(const QString& winner);
};

#endif
