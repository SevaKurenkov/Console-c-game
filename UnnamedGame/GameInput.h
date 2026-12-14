#pragma once

#include "GameTypes.h"

#include <string>

// Команда введённая игроком
enum InputCommand {
    Move,
    Exit,
    Invalid,
    Save
};

// Результат разбора ввода
struct InputResult {
    InputCommand command;
    Cell cell;
};

// Чтение и разбор ввода игрока
InputResult ReadCommand();
bool ReadLine(std::string& line);
void WaitForEnter();
