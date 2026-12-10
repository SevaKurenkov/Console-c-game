#pragma once

#include "GameSession.h"

#include <string>

// Вывод доски и сообщений.
class GameView {
public:
    // Рисует доску и состояние партии.
    void Draw(const GameSession& game) const;

    // Приглашение ко вводу хода.
    void PromptMove() const;

    // Выводит обычное сообщение.
    void Message(const std::string& text) const;

    // Выводит сообщение об ошибке.
    void Error(const std::string& text) const;

    // Выводит результат партии.
    void GameOver(const GameSession& game) const;
};
