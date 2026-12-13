#include "MainMenu.h"

#include "ConsoleStyle.h"
#include "GameInput.h"
#include "GameSession.h"
#include "GameView.h"
#include "MatchLoop.h"

#include <iostream>

// Реализация MainMenu.

// Главный цикл меню.
void MainMenu::Run() {
    bool running = true;

    while (running) {
        ClearScreen();
        ShowTitle();
        ShowButtons();

        std::cout << "Выберите пункт: ";

        std::string choice;
        if (!ReadLine(choice)) {
            return; // ввод закончился, например нажали Ctrl+Z
        }

        if (choice == "1") {
            NewGame(); // новая игра
        } else if (choice == "2") {
            LoadGame(); // загрузить игру
        } else if (choice == "3") {
            ShowRules(); // правила
        } else if (choice == "4") {
            running = false; // выход из игры
        } else {
            SetColor(Red);
            std::cout << "Неверный пункт. Введите число от 1 до 4.\n";
            ResetColor();
            std::cout << "Нажмите Enter, чтобы продолжить...";
            WaitForEnter();
        }
    }
}

// Большое название игры из блоков.
void MainMenu::ShowTitle() const {
    SetColor(Yellow);
    std::cout << " ████ █   █  ███  █   █ ████ \n";
    std::cout << "█     █   █ █   █ ██ ██ █   █\n";
    std::cout << "█     █████ █   █ █ █ █ ████ \n";
    std::cout << "█     █   █ █   █ █   █ █    \n";
    std::cout << " ████ █   █  ███  █   █ █    \n";
    ResetColor();
    std::cout << '\n';
}

// Четыре кнопки главного меню.
void MainMenu::ShowButtons() const {
    std::cout << "  1. Новая игра\n";
    std::cout << "  2. Загрузить игру\n";
    std::cout << "  3. Правила\n";
    std::cout << "  4. Выход\n\n";
}

// Чтение имени игрока с возможностью вернуться назад.
bool MainMenu::AskName(const std::string& prompt, std::string& name) const {
    while (true) {
        std::cout << prompt;

        if (!ReadLine(name)) {
            return false;
        }

        if (name == "0") {
            return false; // кнопка "Назад"
        }

        if (!name.empty()) {
            return true;
        }

        SetColor(Red);
        std::cout << "Имя не может быть пустым.\n";
        ResetColor();
    }
}

// Новая игра: спрашиваем имена и запускаем партию.
void MainMenu::NewGame() const {
    ClearScreen();
    ShowTitle();

    std::cout << "Новая игра\n\n";
    std::cout << "Введите имена игроков.\n\n";
    std::cout << "  0. Назад\n\n";

    std::string firstPlayer;
    std::string secondPlayer;

    if (!AskName("Имя первого игрока: ", firstPlayer)) {
        return; // игрок выбрал "Назад"
    }

    if (!AskName("Имя второго игрока: ", secondPlayer)) {
        return; // игрок выбрал "Назад"
    }

    // Создаём новую партию.
    GameSession game(firstPlayer, secondPlayer);
    GameView view;
    MatchLoop loop(view);

    // Запускаем партию. Q во время игры возвращает в меню.
    loop.Run(game);

    std::cout << "\nНажмите Enter, чтобы вернуться в меню...";
    WaitForEnter();
}

// Загрузить игру. Файлов сохранений пока нет.
void MainMenu::LoadGame() const {
    ClearScreen();
    ShowTitle();

    std::cout << "Загрузить игру\n\n";
    std::cout << "Сохранений пока нет.\n";
    std::cout << "Когда появятся файлы сохранений, они будут показаны здесь.\n\n";
    std::cout << "  0. Назад\n";

    WaitBack();
}

// Правила игры Chomp.
void MainMenu::ShowRules() const {
    ClearScreen();
    ShowTitle();

    std::cout << "Правила игры Chomp\n\n";
    std::cout << "1. Перед вами шоколадная плитка 4 на 5 клеток.\n";
    std::cout << "2. Левая нижняя клетка A1 — ядовитая.\n";
    std::cout << "3. Игроки ходят по очереди.\n";
    std::cout << "4. За ход нужно выбрать клетку, например A1 или 1A.\n";
    std::cout << "5. Вместе с выбранной клеткой съедаются все клетки\n";
    std::cout << "   справа и сверху от неё.\n";
    std::cout << "6. Кто съест ядовитую клетку A1, тот проигрывает.\n";
    std::cout << "7. Побеждает тот, кто заставит соперника съесть яд.\n";
    std::cout << "8. Во время партии Q возвращает в меню.\n\n";
    std::cout << "  0. Назад\n";

    WaitBack();
}

// Кнопка "Назад": ждём 0.
void MainMenu::WaitBack() const {
    std::string choice;

    while (true) {
        std::cout << "\nВыберите пункт: ";

        if (!ReadLine(choice)) {
            return;
        }

        if (choice == "0") {
            return; // возвращаемся в главное меню
        }

        SetColor(Red);
        std::cout << "Нажмите 0, чтобы вернуться в меню.\n";
        ResetColor();
    }
}
