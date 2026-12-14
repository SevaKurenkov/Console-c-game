#include "GameInput.h"

#include <iostream>
//парсит ввод и возвращает результат
InputResult ReadCommand() {
    InputResult result{Invalid, {0, 0}};
    std::string line;

    if (!ReadLine(line)) {
        result.command = Exit;
        return result;
    }

    if (line == "S") {
        result.command = Save;
        return result;
    }

    for (char& character : line) {//foreach character in line, & - ссылка тк надо менять(иначе изменится копия)
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A'); //явное приведение
        }
    }

    if (line.size() == 1 && line[0] == 'Q') {
        result.command = Exit;
        return result;
    }

    if (line.size() != 2) {
        return result;
    }

    if (line[0] >= 'A' && line[0] <= 'Z' && line[1] >= '1' && line[1] <= '9') {
        result.cell.col = line[0] - 'A';
        result.cell.row = line[1] - '1';
    }
    else if (line[0] >= '1' && line[0] <= '9' && line[1] >= 'A' && line[1] <= 'Z') {
        result.cell.row = line[0] - '1';
        result.cell.col = line[1] - 'A';
    } else {
        return result;
    }

    result.command = Move;
    return result;
}

bool ReadLine(std::string& line) {
    if (!std::getline(std::cin, line)) {
        return false;
    }

    const auto first = line.find_first_not_of(" \t\r\n"); //сам определяет первый нормальный символ и возвращает его индекс

    if (first == std::string::npos) { //по сути проверяем что строка пустая или из пробелов и тд
        line.clear();
        return true;
    }

    const auto last = line.find_last_not_of(" \t\r\n"); //сам определяет последний нормальный символ и возвращает его индекс
    line = line.substr(first, last - first + 1); //берёт подстроку с первого до последнего
    return true;
}

void WaitForEnter() {
    std::string line;
    ReadLine(line);
}
