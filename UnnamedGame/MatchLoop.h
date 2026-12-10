#pragma once

#include "GameSession.h"
#include "GameView.h"

// Цикл одной партии.
class MatchLoop {
public:
    MatchLoop(GameView& view);

    // Возвращает true, если партия закончена, и false, если игрок вышел.
    bool Run(GameSession& game);

private:
    GameView& m_view;
};
