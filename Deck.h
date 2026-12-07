#ifndef DECK_H
#define DECK_H

#include "Card.h"
#include "Pile.h"

class Deck {
private:
    Pile<Card> drawPile;
    Pile<Card> discardPile;
    void refill();

public:
    Deck();
    void reset();
    Card draw();
    Card startCard();
    void discard(const Card& c);
    const Card& top() const;
    int drawSize() const { return drawPile.size(); }
};

#endif
