#include "GameView.h"

#include "ConsoleStyle.h"

#include <iostream>

// Реализация GameView - по сути команды для красивого вывода
void GameView::Draw(const GameSession& game) const {
    ClearScreen();
    const GameBoard& board = game.GetBoard();

    std::cout << "Chomp\n\n";

    for (int row = board.Rows() - 1; row >= 0; --row) {
        std::cout << (row + 1) << " ";

        for (int col = 0; col < board.Cols(); ++col) {
            const CellState state = board.At({row, col});

            if (state == Poison) {
                SetColor(Red);
            } else if (state == Eaten) {
                SetColor(Gray);
            } else {
                SetColor(Yellow);
            }

            std::cout << u8"\u25A0 ";
            ResetColor();
        }

        std::cout << '\n';
    }

    // Буквы находятся снизу, чтобы A1 был ядом в левом нижнем углу.
    std::cout << "  ";
    for (int col = 0; col < board.Cols(); ++col) {
        std::cout << char('A' + col) << " ";
    }
    std::cout << "\n\n";

    if (!game.IsOver()) {
        std::cout << "Ход: " << game.CurrentPlayerName()
                  << "   Осталось: " << board.Remaining()
                  << "   Ход №" << game.MoveCount() + 1 << '\n';
    }
}

void GameView::PromptMove() const {
    std::cout << "Введите ход (A1 или 1A), Q — выход: ";
}

void GameView::Message(const std::string& text) const {
    std::cout << text << '\n';
}

void GameView::Error(const std::string& text) const {
    SetColor(Red);
    std::cout << text << '\n';
    ResetColor();
}

void GameView::GameOver(const GameSession& game) const {
    SetColor(Yellow);
    std::cout << "Победитель: " << game.WinnerName() << '\n';
    ResetColor();
    std::cout << "Ядовитая плитка съедена. Игра окончена.\n";
}
