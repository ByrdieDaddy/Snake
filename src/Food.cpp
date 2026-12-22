#include "Food.h"
#include "Grid.h"
#include <random>

Food::Food(Color color) : color(color) {}

void Food::spawnFood(const Snake &snake)
{
    bool validPosition = true;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> randCol(0, Grid::COLS - 1);
    std::uniform_int_distribution<int> randRow(0, Grid::ROWS - 1);
    do
    {
        validPosition = true;
        int randomCol = randCol(gen) * Grid::CELL_SIZE;
        int randomRow = randRow(gen) * Grid::CELL_SIZE;

        position.x = randomCol;
        position.y = randomRow;

        for (size_t i = 0; i < snake.snakeBody.size(); i++)
        {
            if (position.x == snake.snakeBody[i].x && position.y == snake.snakeBody[i].y)
            {
                validPosition = false;
                break;
            }
        }
    } while (!validPosition);
}
void Food::draw() const
{
    DrawRectangle(position.x, position.y, Grid::CELL_SIZE, Grid::CELL_SIZE, color);
}

Rectangle Food::getRect() const
{
    return {position.x, position.y, Grid::CELL_SIZE, Grid::CELL_SIZE};
}