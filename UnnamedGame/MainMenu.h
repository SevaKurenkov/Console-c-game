#pragma once

#include <string>
#include "TopScores.h"

//Это предварительное объявление. Оно сообщает компилятору, что класс GameSession существует
class GameSession;

// Главное меню игры Chomp.
// Показывает название игры и четыре кнопки.
class MainMenu {
public:
    // Запускает меню. Возвращается после выбора "Выход".
    void Run();

private:
    void LoadGame();

    //PlayGame(...) принимает уже готовую партию и запускает MatchLoop
    void PlayGame(GameSession& game,
        const std::string& firstPlayer,
        const std::string& secondPlayer);

    TopScores m_topScores;

    // Рисует большое название игры CHOMP.
    void ShowTitle() const;

    // Показывает четыре кнопки главного меню.
    void ShowButtons() const;

    // Спрашивает имя игрока.
    // Возвращает false, если игрок выбрал "Назад" (ввёл 0).
    bool AskName(const std::string& prompt, std::string& name) const;

    // Кнопка "Новая игра": создаёт и запускает новую партию.
    void NewGame();

    // Кнопка "Правила": показывает правила игры Chomp.
    void ShowRules() const;

    // Ждёт нажатия кнопки "Назад" (0).
    void WaitBack() const;
};
