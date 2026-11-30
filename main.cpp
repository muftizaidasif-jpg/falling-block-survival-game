#include "raylib.h"

int main() {
    //game window initialization
    const int screenWidth = 1000;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Dodge the Blocks");

    //game frame rate
    SetTargetFPS(60);
    //main loop
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(DARKBLUE);
        
        DrawText("DODGE THE BLOCKS", 300, 100, 40 , WHITE);
        DrawText("Game is starting...", 390, 300, 20, LIGHTGRAY);
        EndDrawing();


    }

    CloseWindow();

    return 0;

}
