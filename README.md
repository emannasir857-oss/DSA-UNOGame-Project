# 🃏 UNO Game — DSA Project (Qt C++)

## DSA Concepts Used

| Concept | Where Used | File |
|---|---|---|
| **Linked List** | Player's hand (`HandList`) | `card.h` |
| **Stack (LIFO)** | Discard pile (`CardStack`) | `card.h` |
| **Queue (FIFO)** | Draw pile (`CardQueue`) | `card.h` |
| **Insertion Sort** | Sort hand by color+value | `card.h` → `HandList::sortHand()` |
| **Linear Search** | Find first playable card in hand | `card.h` → `HandList::findPlayable()` |

---

## How to Build

### Requirements
- Qt 5.15+ or Qt 6.x
- Qt Creator (recommended) or `qmake` + `make`

### Build via Qt Creator
1. Open **Qt Creator**
2. File → Open Project → select `UnoGame.pro`
3. Configure kit (MinGW / MSVC / GCC)
4. Press ▶ **Run**

### Build via Command Line
```bash
cd UnoGame
qmake UnoGame.pro
make          # Linux/Mac
mingw32-make  # Windows with MinGW
./UnoGame
```

---

## How to Play
1. Launch the app → choose number of AI opponents (1–3)
2. Cards in **your hand** appear at the bottom
3. **Click a card** to play it (green-highlighted = playable)
4. **Draw Card** — draws from the Queue (draw pile)
5. **Sort Hand** — sorts your Linked List using Insertion Sort
6. Wild/+4 cards open a color picker dialog
7. AI opponents play automatically

---

## Project Structure

```
UnoGame/
├── main.cpp          — Entry point
├── UnoGame.pro       — Qt project file
├── card.h            — Card struct + DSA: HandList, CardStack, CardQueue
├── gameengine.h      — Game logic (rules, AI, shuffle)
├── mainwindow.h      — UI declarations
└── mainwindow.cpp    — UI implementation (Qt Widgets)
```

---

## DSA Explanation (for viva)

### Linked List (HandList)
Each player's hand is a **singly linked list** of `CardNode` objects.
- `addCard()` → O(n) append
- `removeAt(i)` → O(n) traversal + O(1) removal
- `sortHand()` → Insertion Sort O(n²)

### Stack (CardStack)
The discard pile is a **stack** — cards are pushed on top and `peek()` returns the current top card without removing it. LIFO behavior matches real UNO discard pile.

### Queue (CardQueue)
The draw pile is a **queue** — cards are added at the rear and drawn from the front. FIFO behavior ensures fair card distribution.

### Sorting
`HandList::sortHand()` implements **Insertion Sort** directly on linked list nodes, sorting by `color` then `value`.

### Searching
`HandList::findPlayable()` implements **Linear Search** — scans each node to find the first card that can legally be played on the top card.
