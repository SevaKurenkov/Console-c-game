#include "SaveManager.h"

#include <fstream>
#include <iomanip>
#include <system_error>


std::optional<GameSessionData> SaveManager::Load(
    const std::filesystem::path& path) {
    std::ifstream file(path);
    std::string header;
    int version = 0;

    if (!(file >> header >> version) || header != "CHOMP_SAVE" || version != 1) {
        //std::nullopt — специальная константа из <optional>, которая означает «значение отсутствует»
        return std::nullopt;
    }

    GameSessionData data{};
    BoardData& board = data.board;

    if (!(file >> std::quoted(data.firstPlayer) >> std::quoted(data.secondPlayer)
        >> data.moveCount >> board.rows >> board.cols)) {
        return std::nullopt;
    }

    if (data.firstPlayer.empty() || data.secondPlayer.empty() ||
        data.moveCount < 0 || board.rows < 1 || board.rows > 9 ||
        board.cols < 1 || board.cols > 26) {
        return std::nullopt;
    }

    //создаем доску -- вектор рядов.К
    // аждый ряд -- вектор клеток
    board.cells.resize(board.rows);
    int eatenCount = 0;

    for (int row = 0; row < board.rows; ++row) {
        std::string digits;
        if (!(file >> digits) || digits.size() != static_cast<std::size_t>(board.cols)) {
            return std::nullopt;
        }

        for (int col = 0; col < board.cols; ++col) {
            const char digit = digits[col];
            const bool isPoisonCell = row == 0 && col == 0;

            if (digit < '0' || digit > '2' || ((digit == '2') != isPoisonCell)) {
                return std::nullopt;
            }

            //digit - '0' превращает символ '0', '1' или '2' в число.
            // Затем static_cast<CellState> превращает число в состояние клетки,
            // а push_back добавляет клетку в нужный ряд.
            const CellState cell = static_cast<CellState>(digit - '0');
            board.cells[row].push_back(cell);

            //eatenCount нужен для проверки сохранения.
            // Каждый ход съедает хотя бы одну новую клетку.
            // Если в файле записано 3 хода, а съедены только 2 клетки, такое сохранение невозможно.
            if (cell == Eaten) {
                ++eatenCount;
            }
        }
    }

    //std::ws — манипулятор потока чтения. ws сокращённо от whitespace, то есть пробельных символов.
    //file >> std::ws; пропускает пробелы, табуляции и переносы строк после последнего ряда доски.
    // Если дальше есть какой-то текст, поток остановится перед ним
    file >> std::ws;
    if (file.bad() || !file.eof() || data.moveCount > eatenCount ||
        (data.moveCount == 0 && eatenCount != 0)) {
        return std::nullopt;
    }

    //если успешно прочитан файл правильного формата, возвращается гейм дата
    return data;
}


bool SaveManager::Save(const GameSession& game,
    const std::filesystem::path& path) {
    if (game.IsOver()) {
        return false;
    }

    const GameSessionData data = game.ToData();

    std::filesystem::path tempPath = path;
    tempPath += ".tmp";

    std::ofstream file(tempPath);
    if (!file) {
        return false;
    }

    file << "CHOMP_SAVE 1\n";
    file << std::quoted(data.firstPlayer) << '\n';
    file << std::quoted(data.secondPlayer) << '\n';
    file << data.moveCount << '\n';
    file << data.board.rows << ' ' << data.board.cols << '\n';

    //Записывает доску по ряду в строчку
    //static_cast<int>(cell) превращает состояние клетки в число.
    // 0 для съеденной клетки, 1 для шоколада и 2 для яда
    //число берут из enum CellState
    for (const auto& row : data.board.cells) {
        for (CellState cell : row) {
            file << static_cast<int>(cell);
        }
        file << '\n';
    }

    file.close();

    std::error_code error;
    if (file) {
        std::filesystem::rename(tempPath, path, error);
        if (!error) {
            return true;
        }
    }

    std::filesystem::remove(tempPath, error);
    return false;
}