#include "game/Game.h"
#include <iostream>

int main(int argc, char const *argv[]) {
    try {
        Game game;
        game.Run();
    } catch (const std::exception& e) {
        std::cerr << "Critical Error: " << e.what() << std::endl;
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Critical Error", e.what(), nullptr);
        return -1;
    }

    return 0;
}