#include "GameBoard.h"

GameBoard::GameBoard(int rows, int cols)
    : m_rows(rows), m_cols(cols), m_remaining(0) {
    Reset();
}

int GameBoard::Rows() const {
    return m_rows;
}

int GameBoard::Cols() const {
    return m_cols;
}

int GameBoard::Remaining() const {
    return m_remaining;
}

bool GameBoard::IsInside(Cell cell) const {
    return cell.row >= 0 && cell.row < m_rows &&
           cell.col >= 0 && cell.col < m_cols;
}

bool GameBoard::IsPoison(Cell cell) const {
    return At(cell) == Poison;
}

bool GameBoard::CanEat(Cell cell) const {
    return IsInside(cell) && At(cell) != Eaten;
}

CellState GameBoard::At(Cell cell) const {
    return m_cells[cell.row][cell.col];
}

void GameBoard::Eat(Cell cell) {
    for (int row = cell.row; row < m_rows; ++row) {
        for (int col = cell.col; col < m_cols; ++col) {
            if (m_cells[row][col] != Eaten) {
                m_cells[row][col] = Eaten;
                --m_remaining;
            }
        }
    }
}

void GameBoard::Reset() {
    m_cells.assign(m_rows, std::vector<CellState>(m_cols, Chocolate));
    m_cells[0][0] = Poison;
    m_remaining = m_rows * m_cols;
}

BoardData GameBoard::ToData() const {
    return {m_rows, m_cols, m_cells};
}

void GameBoard::FromData(const BoardData& data) {
    m_rows = data.rows;
    m_cols = data.cols;
    m_cells = data.cells;
    m_remaining = 0;

    for (const auto& row : m_cells) {
        for (CellState state : row) {
            if (state != Eaten) {
                ++m_remaining;
            }
        }
    }
}
