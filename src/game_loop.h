#include <raylib.h>

#ifndef game_loop
#define game_loop

void Game_Loop();

// Player
typedef struct Player {
    Vector2 player_pos;
    Vector2 player_velocity;
    Texture2D player_tex;
} Player;

#endif