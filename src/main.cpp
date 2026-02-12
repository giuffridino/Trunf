#include "raylib.h"
#include "game/game.h"
#include <iostream>

int main()
{
    InitWindow(1920, 1080, "Trunf");
    SetTargetFPS(60);

    Game game;
    game.Start();
    
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        game.Update(deltaTime);
        
        BeginDrawing();
        ClearBackground(MAROON);
        game.Draw();
        EndDrawing();
    }
    
    game.Cleanup();
    CloseWindow();
    
    return 0;
}