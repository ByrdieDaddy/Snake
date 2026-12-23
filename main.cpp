#include "Game.h"

int main()
{
    static constexpr int SCREEN_WIDTH = 800;
    static constexpr int SCREEN_HEIGHT = 600;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
    InitAudioDevice();
    SetTargetFPS(60);

    {
        Game game;

        while (!WindowShouldClose())
        {

            game.update();

            BeginDrawing();

            ClearBackground(RAYWHITE);

            game.draw();
            EndDrawing();
        }
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}