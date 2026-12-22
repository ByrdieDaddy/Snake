#pragma once
#include "raylib.h"
#include "Snake.h"

struct Food {
    Vector2 position;
    Color color;

    Food(Color color);
    void spawnFood(const Snake& snake);
    void draw() const;
    Rectangle getRect() const;

};