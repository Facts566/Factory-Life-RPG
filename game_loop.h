#include <raylib.h>

#ifndef game_loop
#define game_loop

void Game_Loop();

extern Vector2 player_pos;
extern Vector2 player_velocity;
extern const float speed;
extern float delta_time;

#endif