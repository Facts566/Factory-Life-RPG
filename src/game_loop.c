#include "game_loop.h"
#include <raylib.h>
#include <raymath.h>

const float SPEED = 500.0f;

float delta_time = 0.0f;
Texture2D background_tex;

void Game_Loop() {
    Player player = {0};
    player.player_tex = LoadTexture("resources/player_front.png");
    background_tex = LoadTexture("resources/background.png");

    int tilesY = GetScreenHeight() / background_tex.height + 1;
    int tilesX = GetScreenWidth() / background_tex.width + 1;

    while(!WindowShouldClose()) {
        player.player_velocity.x = 0.0f;
        player.player_velocity.y = 0.0f;

        delta_time = GetFrameTime();

        if(IsKeyDown(KEY_W)) player.player_velocity.y = -SPEED * delta_time;
        if(IsKeyDown(KEY_A)) player.player_velocity.x = -SPEED * delta_time;
        if(IsKeyDown(KEY_S)) player.player_velocity.y = SPEED * delta_time;
        if(IsKeyDown(KEY_D)) player.player_velocity.x = SPEED * delta_time;

        player.player_pos = Vector2Add(player.player_pos, player.player_velocity);

        if(player.player_pos.x < 0) {
            player.player_pos.x = 0;
        }
        if(player.player_pos.y < 0) {
            player.player_pos.y = 0;
        }
        if(player.player_pos.x > GetScreenWidth() - player.player_tex.width) {
            player.player_pos.x = GetScreenWidth() - player.player_tex.width;
        }
        if(player.player_pos.y > GetScreenHeight() - player.player_tex.width) {
            player.player_pos.y = GetScreenHeight() - player.player_tex.width;
        }
        BeginDrawing();
            ClearBackground(GRAY);
            for(int y = 0; y < tilesY; y++) {
                for(int x = 0; x < tilesX; x++) {
                    DrawTexture(background_tex, x * background_tex.width,
                                y * background_tex.height, WHITE);
                }
            }
            DrawTexture(player.player_tex, player.player_pos.x, player.player_pos.y, WHITE);
        EndDrawing();
    }

    UnloadTexture(player.player_tex);
    UnloadTexture(background_tex);
}
