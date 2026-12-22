#include <raylib.h>

#ifndef game_loop
#define game_loop

void Game_Loop();

// Player
typedef struct {
    Vector2 player_pos;
    Vector2 player_velocity;
    Texture2D player_front;
    Texture2D player_back;
    Texture2D player_side;
} Player;

// Game object
typedef struct {
    Rectangle object_collision;
    Texture2D object_tex;
} GameObject;

#endif