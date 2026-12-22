#include <vector>
#include "raylib.h"
#pragma once

struct Snake {
    std::vector<Vector2> snakeBody;
    Vector2 direction;
    Vector2 tail;

    Snake();
    void draw() const;
    void handleInput();
    void move();
    void grow();
    bool hasHitWall() const;
    bool hasHitSelf() const;
    void reset();
    Rectangle getHeadRect() const;
};