#pragma once

#include <vector>

// Координаты клетки.
// row = 0 — нижняя строка, col = 0 — левый столбец.
struct Cell {
    int row;
    int col;
};

// Состояние клетки доски.
enum CellState {
    Eaten,
    Chocolate,
    Poison
};

// Данные доски для сохранения.
struct BoardData {
    int rows;
    int cols;
    std::vector<std::vector<CellState>> cells;
};
