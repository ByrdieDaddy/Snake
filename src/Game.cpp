#include "Game.h"

Game::Game() : 
    restartButton({300, 160, 200, 50}, "RESTART"), resumeButton({300, 160, 200, 50}, "RESUME"), startButton({300, 160, 200, 50}, "START"), food(BLACK),
    gameState(GameState::MENU), moveTimer(0.0f), moveInterval(0.10f), score(0)
    {
        food.spawnFood(snake);
    }

void Game::update()
{
    float dt = GetFrameTime();

    switch (gameState)
    {
        case GameState::MENU:
            if(startButton.isClicked())
            {
                reset();
            }


            break;

        case GameState::IN_GAME:
            moveTimer += dt;

            if (IsKeyPressed(KEY_P))
            {
                gameState = GameState::PAUSED;
                break;
            }

            snake.handleInput();

            if (moveTimer >= moveInterval) 
            {
                snake.move();
                if (snake.hasHitSelf() || snake.hasHitWall())
                {
                    gameState = GameState::LOST;
                    break;
                }

                moveTimer = 0.0f;
            }

            if (CheckCollisionRecs(snake.getHeadRect(), food.getRect()))
            {
                score++;
                snake.grow();
                food.spawnFood(snake);
                audioManager.playSound();

            }
            break;

        case GameState::PAUSED:
            if (IsKeyPressed(KEY_P) || resumeButton.isClicked())
            {
                gameState = GameState::IN_GAME;
                moveTimer = 0.0f;
                break;
            }

            break;

        case GameState::LOST:
            if (restartButton.isClicked())
            {
                reset();
                break;
            }

            break;
    }
}

void Game::draw() const {
    switch(gameState)
    {
        case GameState::MENU:
        {
            startButton.draw();
            break;
        }
        case GameState::IN_GAME:
        {
            grid.draw();
            snake.draw();
            food.draw();
            DrawText(TextFormat("Score: %i", score), 10, 10, 20, RED);
            break;
        }
        case GameState::PAUSED:
        {
            resumeButton.draw();
            break;
        }
        case GameState::LOST:
        {
            DrawText(TextFormat("Final Score: %i", score), GetScreenWidth() / 2, GetScreenHeight() / 2, 50, RED);
            restartButton.draw();
            break;
        }
    }
}

void Game::reset() {
    snake.reset();
    score = 0;
    moveTimer = 0.0f;
    food.spawnFood(snake);
    gameState = GameState::IN_GAME;
}