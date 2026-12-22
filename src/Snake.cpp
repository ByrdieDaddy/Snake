#include "Snake.h"
#include "Grid.h"

Snake::Snake() {
    reset();
}

void Snake::draw() const {
    for (size_t i = 0; i < snakeBody.size(); i++) {
        float xPos = snakeBody[i].x;
        float yPos = snakeBody[i].y;

        DrawRectangle(xPos, yPos, Grid::CELL_SIZE, Grid::CELL_SIZE, GREEN);
    }
}

void Snake::handleInput() {
    Vector2 requestedDirection = direction;

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        requestedDirection.x = 0;
        requestedDirection.y = -1;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        requestedDirection.x = 0;
        requestedDirection.y = 1;
    }
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        requestedDirection.x = -1;
        requestedDirection.y = 0;
    }
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        requestedDirection.x = 1;
        requestedDirection.y = 0;
    }

    if (direction.x != 0) {
        if (requestedDirection.x == -direction.x) {
            requestedDirection = direction;
        }
    }
    else {
        if (requestedDirection.y == -direction.y) {
            requestedDirection = direction;
        }
    }
    direction = requestedDirection;
}

void Snake::move() {
    Vector2 temporary = snakeBody[0];
    tail = snakeBody.back();

    snakeBody[0].x += direction.x * Grid::CELL_SIZE;
    snakeBody[0].y += direction.y * Grid::CELL_SIZE;

    for (size_t i = 1; i < snakeBody.size(); i++) {
        Vector2 temp = snakeBody[i];
        snakeBody[i] = temporary;
        temporary = temp;
    }
}

void Snake::grow() {
    snakeBody.push_back(tail);
}

bool Snake::hasHitWall() const {
    if (snakeBody[0].x < 0 || snakeBody[0].x + Grid::CELL_SIZE > Grid::COLS * Grid::CELL_SIZE|| snakeBody[0].y < 0 || snakeBody[0].y + Grid::CELL_SIZE > Grid::ROWS * Grid::CELL_SIZE) {
        return true;
    }
    return false;
}

bool Snake::hasHitSelf() const {
    for (size_t i = 1; i < snakeBody.size(); i++) {
        Rectangle snakeRect = {snakeBody[i].x, snakeBody[i].y, Grid::CELL_SIZE, Grid::CELL_SIZE};
        if (CheckCollisionRecs(snakeRect, getHeadRect())) {
            return true;
        }
    }
    return false;
}

void Snake::reset() {
    snakeBody.clear();
    float xPos = Grid::COLS / 2 * Grid::CELL_SIZE;
    float yPos = Grid::ROWS / 2 * Grid::CELL_SIZE;
    direction = {1, 0};

    for (int i = 0; i < 3; i ++) {
        Vector2 position = {xPos, yPos};
        snakeBody.push_back(position);
        xPos -= Grid::CELL_SIZE;
    }
}

Rectangle Snake::getHeadRect() const {
    return {snakeBody[0].x, snakeBody[0].y, Grid::CELL_SIZE, Grid::CELL_SIZE};
}