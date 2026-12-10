#pragma once

#include "GameTypes.h"

#include <vector>

// Размер доски по умолчанию.
const int BoardRows = 4;
const int BoardCols = 5;

// Доска Chomp.
// Яд находится в левом нижнем углу — клетка (0, 0), она же A1.
class GameBoard {
public:
    GameBoard(int rows = BoardRows, int cols = BoardCols);

    int Rows() const;
    int Cols() const;
    int Remaining() const;

    bool IsPoison(Cell cell) const;
    bool CanEat(Cell cell) const;
    CellState At(Cell cell) const;

    void Eat(Cell cell);
    void Reset();

    BoardData ToData() const;
    void FromData(const BoardData& data);

private:
    bool IsInside(Cell cell) const;

    int m_rows;
    int m_cols;
    int m_remaining;
    std::vector<std::vector<CellState>> m_cells;
};
