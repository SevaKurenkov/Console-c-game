#include "GameSession.h"


//Это делегирующий конструктор.
// Он принимает данные сохранения и сначала вызывает другой конструктор того же класса GameSession
// — тот, который принимает два имени и размеры доски. Оба конструктора работают с одним объектом
GameSession::GameSession(const GameSessionData& data)
    : GameSession(data.firstPlayer, data.secondPlayer,
        data.board.rows, data.board.cols) {
    m_board.FromData(data.board);
    m_moveCount = data.moveCount;
    m_currentPlayer = m_moveCount % 2;
}

GameSessionData GameSession::ToData() const {
    return { m_board.ToData(), m_players[0], m_players[1], m_moveCount };
}

GameSession::GameSession(std::string firstPlayer, std::string secondPlayer,
                         int rows, int cols)
    : m_board(rows, cols), m_currentPlayer(0), m_moveCount(0),
      m_status(InProgress) {
    m_players[0] = firstPlayer;
    m_players[1] = secondPlayer;
}

const GameBoard& GameSession::GetBoard() const {
    return m_board;
}

const std::string& GameSession::CurrentPlayerName() const {
    return m_players[m_currentPlayer];
}

int GameSession::MoveCount() const {
    return m_moveCount;
}

bool GameSession::IsOver() const {
    return m_status != InProgress;
}

std::string GameSession::WinnerName() const {
    if (m_status == FirstPlayerWon) {
        return m_players[0];
    }

    if (m_status == SecondPlayerWon) {
        return m_players[1];
    }

    return "";
}

bool GameSession::MakeMove(Cell cell) {
    if (!m_board.CanEat(cell)) {
        return false;
    }

    const bool poison = m_board.IsPoison(cell);

    m_board.Eat(cell);
    ++m_moveCount;

    if (poison) {
        m_status = (m_currentPlayer == 0) ? SecondPlayerWon : FirstPlayerWon;
    } else {
        m_currentPlayer = 1 - m_currentPlayer;
    }

    return true;
}

void GameSession::Reset() {
    m_board.Reset();
    m_currentPlayer = 0;
    m_moveCount = 0;
    m_status = InProgress;
}
