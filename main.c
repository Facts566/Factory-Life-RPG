#include <raylib.h>
#include "game_loop.h"

int main() {
    InitWindow(1600, 1200, "Game");

    Game_Loop();

    CloseWindow();
    return 0;
}