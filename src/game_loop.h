#include <raylib.h>

#ifndef game_loop
#define game_loop

void Game_Loop();

typedef struct Player {
    Vector2 player_pos;
    Vector2 player_velocity;
    Texture2D player_tex;
} Player;

extern const float speed;
extern float delta_time;

#endif