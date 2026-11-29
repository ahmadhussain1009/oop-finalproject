#include "heist.h"

int main() {
    try {
        HeistGame game("game_data.txt");
        game.run();
    } catch (const GameException& e) {
        cerr << "\n[Game Error] " << e.what() << endl;
        return 1;
    } catch (const exception& e) {
        cerr << "\n[System Error] " << e.what() << endl;
        return 1;
    }
    return 0;
}
