#pragma once

// Цвета текста в консоли.
enum ConsoleColor {
    Red,
    Yellow,
    Gray
};

// Включает UTF-8 и ANSI-цвета.
// Требуется Windows 10/11.
void InitConsole();

// Включает цвет текста.
void SetColor(ConsoleColor color);

// Возвращает цвет по умолчанию.
void ResetColor();

// Очищает экран.
void ClearScreen();
