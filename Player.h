#ifndef PLAYER_H
#define PLAYER_H

#include "Card.h"

class Player {
protected:
    string name;
    vector<Card> hand;
    void checkIndex(int i) const;

public:
    Player();
    explicit Player(const string& n);
    virtual ~Player() {}

    const string& getName() const { return name; }
    int  handSize() const { return static_cast<int>(hand.size()); }
    const Card& cardAt(int i) const;

    Player& addCard(const Card& c);
    Player& sortHand();
    Player& clearHand();

    Card playCard(int i);
    bool hasColor(Color c) const;
    bool canPlay(int i, const Card& top, Color active) const;
    bool hasPlayable(const Card& top, Color active) const;
    void showHand(const Card* top = 0, Color active = 'W') const;

    virtual int    chooseCard(const Card& top, Color active) const = 0;
    virtual Color  chooseColor() const = 0;
    virtual bool   playDrawn() const = 0;
    virtual bool   challengeWildFour(const string& accuser, int accuserCards) const = 0;
    virtual bool   isHuman() const = 0;
    virtual string role() const = 0;
    virtual Player* clone() const = 0;

    Player& operator+=(const Card& c) { return addCard(c); }
    bool operator<(const Player& o) const { return hand.size() < o.hand.size(); }
    bool operator>(const Player& o) const { return hand.size() > o.hand.size(); }

    friend ostream& operator<<(ostream& os, const Player& p);
    friend istream& operator>>(istream& is, Player& p);
    friend class Game;
};

class HumanPlayer : public Player {
public:
    HumanPlayer() : Player() {}
    explicit HumanPlayer(const string& n) : Player(n) {}

    int    chooseCard(const Card& top, Color active) const override;
    Color  chooseColor() const override;
    bool   playDrawn() const override;
    bool   challengeWildFour(const string& accuser, int accuserCards) const override;
    bool   isHuman() const override { return true; }
    string role() const override { return "Human"; }
    Player* clone() const override { return new HumanPlayer(*this); }
};

class BotPlayer : public Player {
public:
    BotPlayer() : Player("Bot") {}
    explicit BotPlayer(const string& n) : Player(n) {}

    int    chooseCard(const Card& top, Color active) const override;
    Color  chooseColor() const override;
    bool   playDrawn() const override { return true; }
    bool   challengeWildFour(const string&, int) const override { return false; }
    bool   isHuman() const override { return false; }
    string role() const override { return "Bot"; }
    Player* clone() const override { return new BotPlayer(*this); }
};

#endif
