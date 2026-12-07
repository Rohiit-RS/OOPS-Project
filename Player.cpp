#include "Player.h"

Player::Player() {
    name = "Player";
}

Player::Player(const string& n) {
    name = n;
}

void Player::checkIndex(int i) const {
    if (i < 0 || i >= handSize())
        throw InvalidCardException("position " + to_string(i + 1) + " is not in " + name + "'s hand");
}

const Card& Player::cardAt(int i) const {
    checkIndex(i);
    return hand[i];
}

Player& Player::addCard(const Card& c) {
    hand.push_back(c);
    return *this;
}

Player& Player::clearHand() {
    hand.clear();
    return *this;
}

Player& Player::sortHand() {
    for (int i = 1; i < handSize(); ++i)
        for (int j = i; j > 0 && hand[j] < hand[j - 1]; --j)
            swapValues(hand[j], hand[j - 1]);
    return *this;
}

Card Player::playCard(int i) {
    checkIndex(i);
    Card c = hand[i];
    hand.erase(hand.begin() + i);
    return c;
}

bool Player::hasColor(Color c) const {
    for (int i = 0; i < handSize(); ++i)
        if (hand[i].getColor() == c) return true;
    return false;
}

bool Player::canPlay(int i, const Card& top, Color active) const {
    return cardAt(i).matches(top, active);
}

bool Player::hasPlayable(const Card& top, Color active) const {
    for (int i = 0; i < handSize(); ++i)
        if (canPlay(i, top, active)) return true;
    return false;
}

void Player::showHand(const Card* top, Color active) const {
    for (int i = 0; i < handSize(); ++i) {
        cout << "  " << (i + 1) << ") " << hand[i];
        if (top && canPlay(i, *top, active)) cout << "   <- playable";
        cout << "\n";
    }
}

ostream& operator<<(ostream& os, const Player& p) {
    return os << p.name << " [" << p.role() << "] (" << p.hand.size() << " cards left)";
}

istream& operator>>(istream& is, Player& p) {
    return is >> p.name;
}

int HumanPlayer::chooseCard(const Card& top, Color active) const {
    cout << "\n" << name << ", your hand:\n";
    showHand(&top, active);
    while (true) {
        int v = readInt("Enter card number to play (0 = draw a card): ", 0, handSize());
        if (v == 0) return -1;
        if (canPlay(v - 1, top, active)) return v - 1;
        cout << "  That card doesn't match the top card. Try again.\n";
    }
}

Color HumanPlayer::chooseColor() const {
    int v = readInt(name + ", choose colour: 1) Red  2) Yellow  3) Green  4) Blue : ", 1, 4);
    return "RYGB"[v - 1];
}

bool HumanPlayer::playDrawn() const {
    return readYesNo("Play it now? (y/n): ");
}

bool HumanPlayer::challengeWildFour(const string& accuser, int accuserCards) const {
    (void)accuserCards;
    return readYesNo(name + ", do you challenge the Wild Draw Four played by " + accuser + "? (y/n): ");
}

int BotPlayer::chooseCard(const Card& top, Color active) const {
    int wildIdx = -1;
    for (int i = 0; i < handSize(); ++i) {
        if (!canPlay(i, top, active)) continue;
        if (!hand[i].isWild()) return i;
        if (wildIdx < 0) wildIdx = i;
    }
    return wildIdx;
}

Color BotPlayer::chooseColor() const {
    const string colors = "RYGB";
    int best = 0, bestCount = -1;
    for (int k = 0; k < 4; ++k) {
        int cnt = 0;
        for (int i = 0; i < handSize(); ++i)
            if (hand[i].getColor() == colors[k]) ++cnt;
        if (cnt > bestCount) { bestCount = cnt; best = k; }
    }
    return colors[best];
}
