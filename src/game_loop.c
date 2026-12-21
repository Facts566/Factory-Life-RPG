#include "game_loop.h"
#include <raylib.h>
#include <raymath.h>

const float SPEED = 350.0f;

float delta_time = 0.0f;
Texture2D floor_tex;
Texture2D chair_tex;

Player player = {0};

Rectangle PlayerCollision(void) {
    return (Rectangle) {
        player.player_pos.x,
        player.player_pos.y,
        (float)player.player_tex.width,   
        (float)player.player_tex.height    
    };
};

void Game_Loop() {
    // Textures
    player.player_tex = LoadTexture("resources/player_front.png");
    floor_tex = LoadTexture("resources/floor.png");
    chair_tex = LoadTexture("resources/chair.png");
    chair_tex.width *= 2;
    chair_tex.height *= 2;
    player.player_tex.width *= 2;
    player.player_tex.height *= 2;

    // All objects in game
    GameObject objects[] = {
        {{500, 500, (float)chair_tex.width, (float)chair_tex.height}, chair_tex},
        {{100, 100, (float)chair_tex.width, (float)chair_tex.height}, chair_tex}
    };

    // Objects count = count all bytes of array / count bytes of one element
    int objects_count = sizeof(objects) / sizeof(objects[0]);

    // Count of floor tiles 
    int tilesY = GetScreenHeight() / floor_tex.height + 1;
    int tilesX = GetScreenWidth() / floor_tex.width + 1;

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
        for(int i = 0; i < objects_count; i++) {
            if(CheckCollisionRecs(PlayerCollision(), objects[i].object_collision)) {
                player.player_pos.x -= player.player_velocity.x;
                break;
            }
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
        for(int i = 0; i < objects_count; i++) {
            if(CheckCollisionRecs(PlayerCollision(), objects[i].object_collision)) {
                player.player_pos.y -= player.player_velocity.y;
                break;
            }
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
            // Floor fill
            for(int y = 0; y < tilesY; y++) {
                for(int x = 0; x < tilesX; x++) {
                    DrawTexture(floor_tex, x * floor_tex.width, y * floor_tex.height, WHITE);
                }
            }
            for(int i = 0; i < objects_count; i++) {
                DrawTexture(objects[i].object_tex, (int)objects[i].object_collision.x, (int)objects[i].object_collision.y, WHITE);
            }
            DrawTexture(player.player_tex, player.player_pos.x, player.player_pos.y, WHITE);
        EndDrawing();
    }

    // Memory freeing
    UnloadTexture(player.player_tex);
    UnloadTexture(floor_tex);
    UnloadTexture(chair_tex);
}
