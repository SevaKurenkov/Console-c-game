#include "GameApplication.h"

#include "ConsoleStyle.h"
#include "GameInput.h"
#include "GameSession.h"
#include "GameView.h"
#include "MatchLoop.h"

#include <string>

bool ReadPlayerName(GameView& view, const std::string& prompt,
                    std::string& name) {
    while (true) {
        view.Message(prompt);

        if (!ReadLine(name)) {
            return false;
        }

        if (!name.empty()) {
            return true;
        }

        view.Error("Имя не может быть пустым.");
    }
}

// Реализация GameApplication
int GameApplication::Run() {
    InitConsole(); // utf-8 и цвета консольки

    GameView view; //обьект для команд вывода

    view.Message("Chomp");

    std::string firstPlayer; //имя первого игрока
    std::string secondPlayer; //имя второго игрока

    if (!ReadPlayerName(view, "Введите имя первого игрока:", firstPlayer) ||
        !ReadPlayerName(view, "Введите имя второго игрока:", secondPlayer)) {//см выше + передача комманд вывода
        return 0;
    }

    GameSession game(firstPlayer, secondPlayer);//инициализация сессии 
    MatchLoop loop(view); //инициализация (передача комманд вывода)
    const bool finished = loop.Run(game); // запускает цикл одной партии

    if (finished) { //конец партии
        view.Message("Нажмите Enter, чтобы выйти...");
        WaitForEnter();
    }

    return 0;
}
