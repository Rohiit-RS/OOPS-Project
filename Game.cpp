#include "Game.h"

int Game::gamesPlayed = 0;

Game::Game() {
    deck = new Deck();
    current = 0;
    dir = 1;
    dealer = 0;
    activeColor = 'R';
}

Game::Game(const Game& o) {
    copyPlayers(o);
    deck = new Deck(*o.deck);
    current = o.current;
    dir = o.dir;
    dealer = o.dealer;
    activeColor = o.activeColor;
    events = o.events;
}

Game::~Game() {
    freePlayers();
    delete deck;
}

Game& Game::operator=(const Game& o) {
    if (this != &o) {
        Deck* nd = new Deck(*o.deck);
        delete deck;
        deck = nd;
        freePlayers();
        copyPlayers(o);
        current = o.current;
        dir = o.dir;
        dealer = o.dealer;
        activeColor = o.activeColor;
        events = o.events;
    }
    return *this;
}

void Game::copyPlayers(const Game& o) {
    for (size_t i = 0; i < o.players.size(); ++i)
        players.push_back(o.players[i]->clone());
}

void Game::freePlayers() {
    for (size_t i = 0; i < players.size(); ++i)
        delete players[i];
    players.clear();
}

int Game::nextIndex(int from, int steps) const {
    int n = static_cast<int>(players.size());
    return (((from + dir * steps) % n) + n) % n;
}

void Game::say(const string& msg) {
    cout << msg;
    events += msg;
}

void Game::clearScreen() const {
    cout << flush;
    for (int i = 0; i < 100; ++i) cout << "\n";
}

void Game::drawCards(int idx, int n) {
    int got = 0;
    for (int i = 0; i < n; ++i) {
        try {
            players[idx]->addCard(deck->draw());
            ++got;
        } catch (const DeckExhaustedException&) {
            say("  (No cards left to draw.)\n");
            break;
        }
    }
    say("  " + players[idx]->getName() + " draws " + to_string(got) + " card(s).\n");
}

void Game::showTable() const {
    cout << "\nTop card: " << deck->top() << "   |   Active colour: "
         << Card::colorName(activeColor) << "   |   Direction: "
         << (dir == 1 ? "clockwise" : "counter-clockwise") << "\n";
    cout << "Cards in hand: ";
    for (int i = 0; i < static_cast<int>(players.size()); ++i)
        cout << (i == current ? "[" : "") << players[i]->getName() << ":"
             << players[i]->handSize() << (i == current ? "]" : "") << "  ";
    cout << "\n";
}

void Game::setup() {
    int n = readInt("Number of players (2-10): ", 2, 10);
    for (int i = 0; i < n; ++i) {
        HumanPlayer p;
        cout << "Name of player " << (i + 1) << " (no spaces): ";
        if (!(cin >> p)) throw InputClosedException();
        cin.ignore(10000, '\n');
        if (readYesNo("Is " + p.getName() + " a computer player? (y/n): "))
            players.push_back(new BotPlayer(p.getName()));
        else
            players.push_back(new HumanPlayer(p));
    }
}

int Game::applyCard(int idx, const Card& c, Color prevActive) {
    deck->discard(c);
    if (!c.isWild()) activeColor = c.getColor();
    int n = static_cast<int>(players.size());
    int skips = 0;

    if (c.isWildDrawFour()) {
        activeColor = players[idx]->chooseColor();
        say("  " + players[idx]->getName() + " chooses " + Card::colorName(activeColor) + ".\n");
        int t = nextIndex(idx);
        if (players[t]->isHuman()) {
            clearScreen();
            cout << "Pass the device to " << players[t]->getName() << " and press Enter when ready...";
            cin.get();
            cout << "\n" << players[idx]->getName() << " played Wild Draw Four and chose "
                 << Card::colorName(activeColor) << ".\n"
                 << "Cards in " << players[idx]->getName() << "'s hand: " << players[idx]->handSize() << "\n";
        }
        bool challenge = players[t]->challengeWildFour(players[idx]->getName(),
                                                       players[idx]->handSize());
        if (!challenge) {
            drawCards(t, 4);
            skips = 1;
        } else {
            say("  " + players[t]->getName() + " challenges! " + players[idx]->getName() +
                " must reveal their hand:\n");
            players[idx]->showHand();
            if (players[idx]->hasColor(prevActive)) {
                say("  Illegal play! " + players[idx]->getName() + " draws 4 instead.\n");
                drawCards(idx, 4);
            } else {
                say("  Legal play - challenge fails. " + players[t]->getName() + " draws 6.\n");
                drawCards(t, 6);
                skips = 1;
            }
        }
    } else if (c.isWild()) {
        activeColor = players[idx]->chooseColor();
        say("  " + players[idx]->getName() + " chooses " + Card::colorName(activeColor) + ".\n");
    } else if (c.getValue() == 'S') {
        say("  " + players[nextIndex(idx)]->getName() + " is skipped!\n");
        skips = 1;
    } else if (c.getValue() == 'R') {
        if (n == 2) {
            say("  Reverse (acts as Skip with 2 players)!\n");
            skips = 1;
        } else {
            dir = -dir;
            say("  Direction reversed!\n");
        }
    } else if (c.getValue() == 'D') {
        int t = nextIndex(idx);
        drawCards(t, 2);
        say("  " + players[t]->getName() + " loses their turn.\n");
        skips = 1;
    }
    return skips;
}

void Game::unoPhase(int idx) {
    say("      " + players[idx]->getName() + ": UNO! (only 1 card left)    \n");
}

int Game::takeTurn() {
    Player& p = *players[current];
    bool human = p.isHuman();
    Color prev = activeColor;
    Card top = deck->top();

    if (human) {
        clearScreen();
        cout << "Pass the device to " << p.getName() << " and press Enter when ready...";
        cin.get();
        cout << "\n=== " << p.getName() << "'s turn ===\n";
        if (!events.empty()) cout << "Since your last turn:\n" << events;
        events.clear();
        showTable();
    } else {
        cout << "\n--- " << p.getName() << " (Bot) takes a turn ---\n";
    }

    p.sortHand();
    int choice = p.chooseCard(top, activeColor);

    Card played;
    bool didPlay = false;
    if (choice >= 0) {
        played = p.playCard(choice);
        didPlay = true;
    } else {
        bool gotCard = true;
        Card drawn;
        try {
            drawn = deck->draw();
        } catch (const DeckExhaustedException&) {
            gotCard = false;
        }
        if (gotCard) {
            p.addCard(drawn);
            int idx = p.handSize() - 1;
            if (human) cout << "You drew: " << drawn << "\n";
            if (p.canPlay(idx, top, prev) && p.playDrawn()) {
                played = p.playCard(idx);
                didPlay = true;
            }
            if (!didPlay) say(p.getName() + " draws a card and passes.\n");
        } else {
            say(p.getName() + " cannot draw (no cards left) and passes.\n");
        }
    }

    int skips = 0;
    if (didPlay) {
        say(p.getName() + " plays " + played.toString() + ".\n");
        skips = applyCard(current, played, prev);
        if (p.handSize() == 0) return current;
        if (p.handSize() == 1) unoPhase(current);
    }
    if (human) {
        cout << "\nPress Enter to hide the screen...";
        cin.get();
    }
    current = nextIndex(current, 1 + skips);
    return -1;
}

void Game::handleStartCard(const Card& start) {
    int leftPlayer = nextIndex(dealer);
    activeColor = start.getColor();
    say("Starting card: " + start.toString() + "\n");
    if (start.isWild()) {
        activeColor = players[leftPlayer]->chooseColor();
        say("  " + players[leftPlayer]->getName() + " declares " + Card::colorName(activeColor) + ".\n");
        current = leftPlayer;
    } else if (start.getValue() == 'D') {
        say("  " + players[leftPlayer]->getName() + " draws 2 and forfeits the first turn.\n");
        drawCards(leftPlayer, 2);
        current = nextIndex(leftPlayer);
    } else if (start.getValue() == 'R') {
        dir = -1;
        current = dealer;
        say("  Direction is counter-clockwise; dealer " + players[dealer]->getName() + " starts.\n");
    } else if (start.getValue() == 'S') {
        say("  " + players[leftPlayer]->getName() + " is skipped.\n");
        current = nextIndex(dealer, 2);
    } else {
        current = leftPlayer;
    }
}

void Game::endGame(int winner) {
    ++gamesPlayed;
    cout << "\n\n  " << players[winner]->getName()
         << " played their last card and WINS THE GAME!\n\n"
         << "Cards left in the other hands:\n";
    for (int i = 0; i < static_cast<int>(players.size()); ++i)
        if (i != winner) cout << "  " << *players[i] << "\n";
}

void Game::playGame() {
    try {
        deck->reset();
        int n = static_cast<int>(players.size());
        for (int i = 0; i < n; ++i) players[i]->clearHand();
        dealer = gamesPlayed % n;
        dir = 1;
        events.clear();

        for (int r = 0; r < 7; ++r)
            for (int i = 0; i < n; ++i)
                *players[nextIndex(dealer, i + 1)] += deck->draw();

        cout << "\n             NEW GAME (dealer: "
             << players[dealer]->getName() << ")             \n";
        handleStartCard(deck->startCard());

        int winner = -1;
        while (winner < 0) winner = takeTurn();
        endGame(winner);
    } catch (const UnoException& e) {
        cout << "\n[Game interrupted: " << e.what() << "]\n";
        throw;
    }
}

void Game::run() {
    setup();
    do {
        playGame();
    } while (readYesNo("\nShuffle the whole deck and start a brand-new match? (y/n): "));
    cout << "Thanks for playing! Games played: " << gamesPlayed << "\n";
}
