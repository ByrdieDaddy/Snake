#include "raylib.h"
#include "Grid.h"
#include "Snake.h"
#include "Food.h"
#include "Button.h"

int main()
{
    static constexpr int SCREEN_WIDTH = 800;
    static constexpr int SCREEN_HEIGHT = 600;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
    SetTargetFPS(60);

    Grid grid;
    Snake snake;
    Food food{BLACK};
    Button restartButton({300, 160, 200, 50}, "RESTART");
    Button resumeButton ({300, 160, 200, 50}, "RESUME");

    food.spawnFood(snake);

    float moveTimer = 0.0f;
    constexpr float moveInterval = 0.10;

    bool gameOver = false;
    bool isPaused = false;

    int score = 0;

    while (!WindowShouldClose())
    {

        float dt = GetFrameTime();

        if (!gameOver && IsKeyPressed(KEY_P))
        {
            isPaused = !isPaused;
            moveTimer = 0.0f;
        }

        if (!gameOver && !isPaused)
        {
            moveTimer += dt;
            if (moveTimer >= moveInterval)
            {
                snake.move();
                if (snake.hasHitWall() || snake.hasHitSelf())
                {
                    gameOver = true;
                }
                moveTimer = 0.0f;
            }

            if (CheckCollisionRecs(snake.getHeadRect(), food.getRect()))
            {
                TraceLog(LOG_INFO, "Food Eaten!");
                score++;
                snake.grow();
                food.spawnFood(snake);
            }

            snake.handleInput();
        }
        BeginDrawing();

        ClearBackground(RAYWHITE);
        grid.draw();
        snake.draw();
        food.draw();

        DrawText(TextFormat("Score: %i", score), 10, 10, 20, RED);

        if (gameOver)
        {
            int fontSize = 40;
            int textWidth = MeasureText("GAME OVER!", fontSize);
            int xPos = (GetScreenWidth() - textWidth) / 2;
            int yPos = (GetScreenHeight() - fontSize) / 2;
            DrawText("GAME OVER!", xPos, yPos, fontSize, RED);
            restartButton.draw();

            if (restartButton.isClicked())
            {
                score = 0;
                food.spawnFood(snake);
                snake.reset();
                gameOver = false;
                isPaused = false;
                moveTimer = 0;
            }
        }

        if (isPaused)
        {
            DrawText("PAUSED", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 50, BLACK);
            
            resumeButton.draw();

            if (resumeButton.isClicked()) {
                isPaused = false;
            }
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}