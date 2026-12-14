#pragma once

#include "GameBoard.h"

#include <string>

//Структура сейва партии
struct GameSessionData {
    BoardData board;
    std::string firstPlayer;
    std::string secondPlayer;
    int moveCount;
};

// Состояние партии
enum GameStatus {
    InProgress,
    FirstPlayerWon,
    SecondPlayerWon
};

// Одна партия Chomp: игроки, ходы и победитель
class GameSession {
public:
    //Запрет на неявное приведение
    explicit GameSession(const GameSessionData& data);

    GameSessionData ToData() const;

    GameSession(std::string firstPlayer, std::string secondPlayer,
                int rows = BoardRows, int cols = BoardCols);

    const GameBoard& GetBoard() const;
    const std::string& CurrentPlayerName() const;
    int MoveCount() const;
    bool IsOver() const;
    std::string WinnerName() const;

    bool MakeMove(Cell cell);
    void Reset();

private:
    GameBoard m_board;
    std::string m_players[2];
    int m_currentPlayer;
    int m_moveCount;
    GameStatus m_status;
};
