#pragma once

// Includes
#include "Button.h"
#include "Food.h"
#include "Grid.h"
#include "Snake.h"
#include "AudioManager.h"

enum class GameState {
    MENU,
    IN_GAME,
    PAUSED,
    LOST
};

class Game {
    private:
        Button restartButton;
        Button resumeButton;
        Button startButton;
        Food food;
        Grid grid;
        Snake snake;
        AudioManager audioManager;
        
        GameState gameState;

        float moveTimer;
        const float moveInterval;
        int score;
    public:
        Game();
        void update();
        void draw() const;
        void reset();
};