#include <ctime>
#include "Game.h"

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    cout << "\n              U N O\n\nFirst player to empty their hand wins.\n\n";
    try {
        Game game;
        game.run();
    } catch (const InputClosedException&) {
        cout << "\nInput closed - exiting.\n";
        return 0;
    } catch (const UnoException& e) {
        cerr << "Game error: " << e.what() << "\n";
        return 1;
    } catch (const exception& e) {
        cerr << "Unexpected error: " << e.what() << "\n";
        return 2;
    }
    return 0;
}
