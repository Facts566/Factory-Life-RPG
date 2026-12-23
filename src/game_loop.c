#include "game_loop.h"
#include <raylib.h>
#include <raymath.h>

const float SPEED = 350.0f;

float delta_time = 0.0f;
int anim_key = 0;
Texture2D floor_tex;
Texture2D table_tex;
Texture2D wardrobe_tex;

Player player = {0};

Rectangle PlayerCollision(void) {
    return (Rectangle) {
        player.player_pos.x,
        player.player_pos.y,
        (float)player.player_front.width,   
        (float)player.player_front.height    
    };
};

void Game_Loop() {
    // Textures
    player.player_front = LoadTexture("resources/player_front.png");
    player.player_back = LoadTexture("resources/player_back.png");
    player.player_side = LoadTexture("resources/player_side.png");

    player.player_pos = (Vector2){GetScreenWidth() / 2, GetScreenHeight() / 2};

    floor_tex = LoadTexture("resources/floor.png");
    table_tex = LoadTexture("resources/table.png");
    wardrobe_tex = LoadTexture("resources/wardrobe.png");

    // All objects in game
    GameObject objects[] = {
        {{100, 100, (float)table_tex.width, (float)table_tex.height}, table_tex},
        {{500, 0, (float)wardrobe_tex.width, (float)wardrobe_tex.height}, wardrobe_tex},
    };

    Texture2D player_animations[] = {
        player.player_front, 
        player.player_back, 
        player.player_side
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
        if(player.player_velocity.x != 0) anim_key = 2;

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
        if(player.player_pos.x > GetScreenWidth() - player.player_front.width) {
            player.player_pos.x = GetScreenWidth() - player.player_front.width;
        }

        // Player movement Y
        player.player_pos.y += player.player_velocity.y;
        if(player.player_velocity.y < 0) anim_key = 1;
        else if(player.player_velocity.y > 0) anim_key = 0;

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
        if(player.player_pos.y > GetScreenHeight() - player.player_front.height) {
            player.player_pos.y = GetScreenHeight() - player.player_front.height;
        }

        if(player.player_velocity.x == 0 && player.player_velocity.y == 0) anim_key = 0;

        BeginDrawing();
            ClearBackground(GRAY);
            // Floor fi
            for(int y = 0; y < tilesY; y++) {
                for(int x = 0; x < tilesX; x++) {
                    DrawTexture(floor_tex, x * floor_tex.width, y * floor_tex.height, WHITE);
                }
            }
            for(int i = 0; i < objects_count; i++) {
                DrawTexture(objects[i].object_tex, (int)objects[i].object_collision.x, (int)objects[i].object_collision.y, WHITE);
            }
            DrawTexture(player_animations[anim_key], player.player_pos.x, player.player_pos.y, WHITE);
        EndDrawing();
    }

    // Memory freeing
    UnloadTexture(player.player_front);
    UnloadTexture(player.player_back);
    UnloadTexture(player.player_side);
    UnloadTexture(floor_tex);
    UnloadTexture(table_tex);
    UnloadTexture(wardrobe_tex);
}
