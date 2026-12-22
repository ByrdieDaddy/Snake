#pragma once

struct Grid {
    static constexpr int CELL_SIZE = 20;
    static constexpr int COLS = 40;
    static constexpr int ROWS = 30;

    void draw() const;
};