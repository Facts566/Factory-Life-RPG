#include "game_loop.h"
#include <raylib.h>
#include <raymath.h>

Vector2 player_pos = {400, 300};
Vector2 player_velocity = {0.0f, 0.0f};
const float speed = 500.0f;
float delta_time = 0.0f;
Texture2D player_tex;
Texture2D background_tex;

void Game_Loop() {
    player_tex = LoadTexture("resources/player.png");
    background_tex = LoadTexture("resources/background.png");

    int tilesY = GetScreenHeight() / background_tex.height + 1;
    int tilesX = GetScreenWidth() / background_tex.width + 1;

    while(!WindowShouldClose()) {
        player_velocity.x = 0.0f;
        player_velocity.y = 0.0f;

        delta_time = GetFrameTime();

        if(IsKeyDown(KEY_W)) player_velocity.y = -speed * delta_time;
        if(IsKeyDown(KEY_A)) player_velocity.x = -speed * delta_time;
        if(IsKeyDown(KEY_S)) player_velocity.y = speed * delta_time;
        if(IsKeyDown(KEY_D)) player_velocity.x = speed * delta_time;

        player_pos = Vector2Add(player_pos, player_velocity);

        if(player_pos.x < 0) {
            player_pos.x = 0;
        }
        if(player_pos.y < 0) {
            player_pos.y = 0;
        }
        if(player_pos.x > GetScreenWidth() - player_tex.width) {
            player_pos.x = GetScreenWidth() - player_tex.width;
        }
        if(player_pos.y > GetScreenHeight() - player_tex.width) {
            player_pos.y = GetScreenHeight() - player_tex.width;
        }
        BeginDrawing();
            ClearBackground(GRAY);
            for(int y = 0; y < tilesY; y++) {
                for(int x = 0; x < tilesX; x++) {
                    DrawTexture(background_tex, x * background_tex.width,
                                y * background_tex.height, WHITE);
                }
            }
            DrawTexture(player_tex, player_pos.x, player_pos.y, WHITE);
        EndDrawing();
    }

    UnloadTexture(player_tex);
    UnloadTexture(background_tex);
}
