#pragma once

#include <string>

// Главное меню игры Chomp.
// Показывает название игры и четыре кнопки.
class MainMenu {
public:
    // Запускает меню. Возвращается после выбора "Выход".
    void Run();

private:
    // Рисует большое название игры CHOMP.
    void ShowTitle() const;

    // Показывает четыре кнопки главного меню.
    void ShowButtons() const;

    // Спрашивает имя игрока.
    // Возвращает false, если игрок выбрал "Назад" (ввёл 0).
    bool AskName(const std::string& prompt, std::string& name) const;

    // Кнопка "Новая игра": создаёт и запускает новую партию.
    void NewGame() const;

    // Кнопка "Загрузить игру": показывает список сохранений.
    void LoadGame() const;

    // Кнопка "Правила": показывает правила игры Chomp.
    void ShowRules() const;

    // Ждёт нажатия кнопки "Назад" (0).
    void WaitBack() const;
};
