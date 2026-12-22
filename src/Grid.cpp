#include "Grid.h"
#include "raylib.h"

void Grid::draw() const {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int xPos = col * CELL_SIZE;
            int yPos = row * CELL_SIZE;
            DrawRectangle(xPos, yPos, CELL_SIZE, CELL_SIZE, BLUE);
            DrawRectangleLines(xPos, yPos, CELL_SIZE, CELL_SIZE, BLACK);
        }
    }
}