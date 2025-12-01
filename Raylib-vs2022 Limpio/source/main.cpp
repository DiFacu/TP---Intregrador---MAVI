#include <vld.h>
#include "raylib.h"

int main(){
    InitWindow(800,450,"TP Final");
    InitAudioDevice();
    Sound jump = LoadSound("assets/jump.wav");

    bool start=true;
    Rectangle player={210,200,40,40};
    Vector2 vel={0,0};
    float gravity=0.6f;
    bool jumping=false;
    bool color=false;

    Rectangle groundL={0,350,300,100};
    Rectangle groundR={500,350,300,100};
    Rectangle plat1={200,250,120,20};
    Rectangle plat2={450,220,140,20};
    Rectangle water={300,350,200,100};
    Rectangle door={730,270,40,80};

    bool gameOver=false, done=false;

    SetTargetFPS(60);

    while(!WindowShouldClose()){
        if(start){
            BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawText("INICIAR JUEGO",290,180,40,BLACK);
            DrawText("Click para comenzar",310,240,20,BLACK);
            EndDrawing();
            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) start=false;
            continue;
        }

        if(gameOver && IsKeyPressed(KEY_R)){
            player.x=210; player.y=200;
            vel={0,0};
            jumping=false;
            gameOver=false;
        }

        if(!gameOver && !done){
            // movement
            if(IsKeyDown(KEY_A)) player.x-=4;
            if(IsKeyDown(KEY_D)) player.x+=4;

            // left boundary
            if(player.x < 0) player.x = 0;

            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) color=!color;

            if(IsKeyPressed(KEY_SPACE) && !jumping){
                vel.y=-12;
                jumping=true;
                PlaySound(jump);
            }

            vel.y+=gravity;
            player.y+=vel.y;

            auto land=[&](Rectangle r){
                if(CheckCollisionRecs(player,r) && vel.y>0){
                    player.y=r.y-player.height;
                    vel.y=0;
                    jumping=false;
                }
            };

            land(groundL); land(groundR);
            land(plat1); land(plat2);

            if(CheckCollisionRecs(player,water)) gameOver=true;

            if(CheckCollisionRecs(player,door)){
                done=true;
                CloseWindow();
                break;
            }
        }

        BeginDrawing();
        ClearBackground(SKYBLUE);

        DrawRectangleRec(groundL,GREEN);
        DrawRectangleRec(groundR,GREEN);
        DrawRectangleRec(plat1,BROWN);
        DrawRectangleRec(plat2,BROWN);
        DrawRectangleRec(water,BLUE);
        DrawRectangleRec(door,DARKBROWN);

        DrawRectangleRec(player, color? RED:WHITE);

        // position text
        DrawText(TextFormat("Pos X: %.1f  Y: %.1f", player.x, player.y), 10, 10, 20, BLACK);

        if(gameOver) DrawText("PERDISTE (R para reiniciar)",200,180,30,BLACK);

        EndDrawing();
    }

    UnloadSound(jump);
    CloseAudioDevice();
    return 0;
}
