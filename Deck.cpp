#include "Deck.h"

Deck::Deck() {
    reset();
}

void Deck::reset() {
    drawPile.clear();
    discardPile.clear();
    const string colors = "RYGB";
    const string values = "123456789SRD";
    for (size_t c = 0; c < colors.size(); ++c) {
        drawPile.push(Card(colors[c], '0'));
        for (size_t v = 0; v < values.size(); ++v) {
            drawPile.push(Card(colors[c], values[v]));
            drawPile += Card(colors[c], values[v]);
        }
    }
    for (int i = 0; i < 4; ++i) {
        drawPile.push(Card('W', 'W'));
        drawPile.push(Card('W', '4'));
    }
    drawPile.shuffle();
}

void Deck::refill() {
    if (discardPile.size() <= 1) return;
    Card topCard = discardPile.pop();
    while (!discardPile.empty())
        drawPile.push(discardPile.pop());
    drawPile.shuffle();
    discardPile.push(topCard);
    cout << "  (Draw pile empty - discard pile reshuffled)\n";
}

Card Deck::draw() {
    if (drawPile.empty()) refill();
    try {
        return drawPile.pop();
    } catch (const EmptyPileException&) {
        throw DeckExhaustedException();
    }
}

Card Deck::startCard() {
    Card c = draw();
    while (c.isWildDrawFour()) {
        drawPile.insertMiddle(c);
        c = draw();
    }
    discardPile.push(c);
    return c;
}

void Deck::discard(const Card& c) {
    discardPile.push(c);
}

const Card& Deck::top() const {
    return discardPile.top();
}
