#ifndef CARD_H
#define CARD_H
#include <QString>
#include <QColor>
enum CardColor { RED, YELLOW, GREEN, BLUE, WILD_COLOR };
enum CardValue {
    ZERO=0, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE,
    SKIP, REVERSE, DRAW_TWO,
    WILD, WILD_DRAW_FOUR
};
struct Card {
    CardColor color;
    CardValue value;

    Card(CardColor c = WILD_COLOR, CardValue v = WILD)
        : color(c), value(v) {}

    QString colorName() const {
        switch(color) {
            case RED:        return "Red";
            case YELLOW:     return "Yellow";
            case GREEN:      return "Green";
            case BLUE:       return "Blue";
            case WILD_COLOR: return "Wild";
        }
        return "";
    }

    QString valueName() const {
        if (value <= NINE) return QString::number(value);
        switch(value) {
            case SKIP:          return "Skip";
            case REVERSE:       return "Reverse";
            case DRAW_TWO:      return "+2";
            case WILD:          return "Wild";
            case WILD_DRAW_FOUR:return "+4";
            default:            return "";
        }
    }

    QString displayText() const {
        if (value == WILD || value == WILD_DRAW_FOUR)
            return valueName();
        return colorName() + "\n" + valueName();
    }

    QColor qtColor() const {
        switch(color) {
            case RED:        return QColor(220, 50, 50);
            case YELLOW:     return QColor(240, 190, 40);
            case GREEN:      return QColor(50, 170, 80);
            case BLUE:       return QColor(50, 100, 220);
            case WILD_COLOR: return QColor(60, 60, 60);
        }
        return Qt::black;
    }

    bool canPlayOn(const Card& top, CardColor chosenWildColor) const {
        if (value == WILD || value == WILD_DRAW_FOUR) return true;
        CardColor effectiveTopColor = (top.value == WILD || top.value == WILD_DRAW_FOUR)
                                      ? chosenWildColor : top.color;
        return color == effectiveTopColor || value == top.value;
    }
};
struct CardNode {
    Card data;
    CardNode* next;
    CardNode(Card c) : data(c), next(nullptr) {}
};
class HandList {
public:
    CardNode* head;
    int size;

    HandList() : head(nullptr), size(0) {}

    ~HandList() { clear(); }

    void addCard(Card c) {
        CardNode* node = new CardNode(c);
        if (!head) { head = node; }
        else {
            CardNode* cur = head;
            while (cur->next) cur = cur->next;
            cur->next = node;
        }
        size++;
    }
    Card removeAt(int index) {
        CardNode* prev = nullptr;
        CardNode* cur = head;
        for (int i = 0; i < index && cur; i++) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) throw std::out_of_range("Index out of range");
        Card c = cur->data;
        if (prev) prev->next = cur->next;
        else head = cur->next;
        delete cur;
        size--;
        return c;
    }

    Card getAt(int index) const {
        CardNode* cur = head;
        for (int i = 0; i < index && cur; i++) cur = cur->next;
        if (!cur) throw std::out_of_range("Index out of range");
        return cur->data;
    }

    void clear() {
        while (head) {
            CardNode* tmp = head;
            head = head->next;
            delete tmp;
        }
        size = 0;
    }
    void sortHand() {
        if (!head || !head->next) return;
        for (CardNode* i = head; i->next; i = i->next) {
            for (CardNode* j = i->next; j; j = j->next) {
                bool swap = false;
                if (i->data.color > j->data.color) swap = true;
                else if (i->data.color == j->data.color && i->data.value > j->data.value) swap = true;
                if (swap) std::swap(i->data, j->data);
            }
        }
    }
    int findPlayable(const Card& top, CardColor chosenColor) const {
        CardNode* cur = head;
        int idx = 0;
        while (cur) {
            if (cur->data.canPlayOn(top, chosenColor)) return idx;
            cur = cur->next;
            idx++;
        }
        return -1;
    }
};
struct StackNode {
    Card data;
    StackNode* next;
    StackNode(Card c) : data(c), next(nullptr) {}
};

class CardStack {
public:
    StackNode* top;
    int size;

    CardStack() : top(nullptr), size(0) {}
    ~CardStack() { clear(); }

    void push(Card c) {
        StackNode* node = new StackNode(c);
        node->next = top;
        top = node;
        size++;
    }

    Card pop() {
        if (!top) throw std::underflow_error("Stack empty");
        Card c = top->data;
        StackNode* tmp = top;
        top = top->next;
        delete tmp;
        size--;
        return c;
    }

    Card peek() const {
        if (!top) throw std::underflow_error("Stack empty");
        return top->data;
    }

    bool isEmpty() const { return top == nullptr; }

    void clear() {
        while (top) {
            StackNode* tmp = top;
            top = top->next;
            delete tmp;
        }
        size = 0;
    }
};
struct QueueNode {
    Card data;
    QueueNode* next;
    QueueNode(Card c) : data(c), next(nullptr) {}
};

class CardQueue {
public:
    QueueNode* front;
    QueueNode* rear;
    int size;

    CardQueue() : front(nullptr), rear(nullptr), size(0) {}
    ~CardQueue() { clear(); }

    void enqueue(Card c) {
        QueueNode* node = new QueueNode(c);
        if (!rear) { front = rear = node; }
        else { rear->next = node; rear = node; }
        size++;
    }

    Card dequeue() {
        if (!front) throw std::underflow_error("Queue empty");
        Card c = front->data;
        QueueNode* tmp = front;
        front = front->next;
        if (!front) rear = nullptr;
        delete tmp;
        size--;
        return c;
    }

    bool isEmpty() const { return front == nullptr; }

    void clear() {
        while (front) {
            QueueNode* tmp = front;
            front = front->next;
            delete tmp;
        }
        rear = nullptr;
        size = 0;
    }
};

#endif
