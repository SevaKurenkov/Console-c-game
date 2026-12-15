#define NOMINMAX // — это директива препроцессора, которая запрещает заголовочному файлу <windows.h> объявлять свои встроенные макросы min и max.
#define WIN32_LEAN_AND_MEAN // — это директива препроцессора, которая ускоряет компиляцию и предотвращает конфликты имен, отключая редко используемые модули при подключении 
#include <windows.h> // — это подключение главного заголовочного файла Windows API (WinAPI), который открывает программе прямой доступ к системным функциям операционной системы Windows

#include "ConsoleStyle.h"
#include <cstdlib>
#include <iostream>

// Включает UTF-8 и ANSI-цвета
void InitConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE); // — это получение системного дескриптора (идентификатора) стандартного потока вывода (консоли), чтобы управлять её настройками через функции Windows API
    DWORD mode = 0; // — это объявление беззнаковой 32-битной целочисленной переменной (типа unsigned long), которая инициализируется нулем для дальнейшего хранения битовых флагов настроек консоли Windows.

    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &mode) != 0) { // INVALID_HANDLE_VALUE — специальная константа «недействительный дескриптор» GetConsoleMode(output, &mode) - настройки режима работы
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING); // — это применение новых настроек консоли, которое включает поддержку ANSI
    }
}

// Включает цвет текста
void SetColor(ConsoleColor color) {
    switch (color) {
    case Red:
        std::cout << "\x1b[31m";
        break;
    case Yellow:
        std::cout << "\x1b[33m";
        break;
    case Gray:
        std::cout << "\x1b[90m";
        break;
    }
}

// Возвращает цвет по умолчанию
void ResetColor() {
    std::cout << "\x1b[0m";
}

// Очищает экран
void ClearScreen() {
    std::system("cls");
}
