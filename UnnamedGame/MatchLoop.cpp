#include "MatchLoop.h"

#include "GameInput.h"

MatchLoop::MatchLoop(GameView& view) : m_view(view) {
}

bool MatchLoop::Run(GameSession& game) {
    while (!game.IsOver()) {
        m_view.Draw(game); //выводим доску
        m_view.PromptMove(); //пишем что ждём ввод

        const InputResult input = ReadCommand(); //читаем команду 

        if (input.command == Exit) {//команда выхода
            return false;
        }

        if (input.command == Invalid) {//неверная команда
            m_view.Error("Неверный ввод. Введите A1, 1A или Q.");
            m_view.Message("Нажмите Enter, чтобы продолжить...");
            WaitForEnter();
            continue;
        }

        if (!game.MakeMove(input.cell)) {//команда хода но неправильная
            m_view.Error("Так ходить нельзя. Выберите другую клетку.");
            m_view.Message("Нажмите Enter, чтобы продолжить...");
            WaitForEnter();
        }
    }

    m_view.Draw(game); //выводим доску
    m_view.GameOver(game); //победитель и игра окончена
    return true;
}
