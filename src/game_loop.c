#include "game_loop.h"
#include <raylib.h>
#include <raymath.h>

const float SPEED = 350.0f;

float delta_time = 0.0f;
Texture2D background_tex;
Texture2D chest_tex;

Player player = {0};

Rectangle PlayerCollision(void) {
    return (Rectangle) {
        player.player_pos.x,        
        player.player_pos.y,
        (float)player.player_tex.width,        
        (float)player.player_tex.height       
    };
};

Rectangle ChestCollision = {500, 500, 0, 0};

void Game_Loop() {
    // Textures
    player.player_tex = LoadTexture("resources/player_front.png");
    background_tex = LoadTexture("resources/background.png");
    chest_tex = LoadTexture("resources/chest.png");

    ChestCollision.width = chest_tex.width;
    ChestCollision.height = chest_tex.height;

    // Count of background tiles 
    int tilesY = GetScreenHeight() / background_tex.height + 1;
    int tilesX = GetScreenWidth() / background_tex.width + 1;

    while(!WindowShouldClose()) {
        player.player_velocity.x = 0.0f;
        player.player_velocity.y = 0.0f;

        delta_time = GetFrameTime();

        // Player controls
        if(IsKeyDown(KEY_W)) player.player_velocity.y = -SPEED * delta_time;
        if(IsKeyDown(KEY_A)) player.player_velocity.x = -SPEED * delta_time;
        if(IsKeyDown(KEY_S)) player.player_velocity.y = SPEED * delta_time;
        if(IsKeyDown(KEY_D)) player.player_velocity.x = SPEED * delta_time;

        // Player movement X
        player.player_pos.x += player.player_velocity.x;
        if(CheckCollisionRecs(PlayerCollision(), ChestCollision)) {
            player.player_pos.x -= player.player_velocity.x;
        }

        // Screen boundaries X
        if(player.player_pos.x < 0) {
            player.player_pos.x = 0;
        }
        if(player.player_pos.x > GetScreenWidth() - player.player_tex.width) {
            player.player_pos.x = GetScreenWidth() - player.player_tex.width;
        }

        // Player movement Y
        player.player_pos.y += player.player_velocity.y;
        if(CheckCollisionRecs(PlayerCollision(), ChestCollision)) {
            player.player_pos.y -= player.player_velocity.y;
        }

        // Screen boundaries Y
        if(player.player_pos.y < 0) {
            player.player_pos.y = 0;
        }
        if(player.player_pos.y > GetScreenHeight() - player.player_tex.height) {
            player.player_pos.y = GetScreenHeight() - player.player_tex.height;
        }

        BeginDrawing();
            ClearBackground(GRAY);
            // Background fill
            for(int y = 0; y < tilesY; y++) {
                for(int x = 0; x < tilesX; x++) {
                    DrawTexture(background_tex, x * background_tex.width,
                                y * background_tex.height, WHITE);
                }
            }
            DrawTexture(player.player_tex, player.player_pos.x, player.player_pos.y, WHITE);
            DrawTexture(chest_tex, 500, 500, WHITE);
        EndDrawing();
    }

    // Memory freeing
    UnloadTexture(player.player_tex);
    UnloadTexture(background_tex);
    UnloadTexture(chest_tex);
}
