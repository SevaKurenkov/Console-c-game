#include "TopScores.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <system_error>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

void TopScores::Show(int n) const {
    if (_leaderboard.empty()) {
        std::cout << "Таблица рейтингов пока пуста.\n";
        return;
    }

    //создаем вектор упорядоченных пар имя + рейтинг
    //_leaderboard.begin() указывает на первую запись при обходе словаря,
    // а _leaderboard.end() обозначает позицию сразу за последней.
    // Конструктор вектора копирует записи из этого диапазона.
    std::vector<std::pair<std::string, float>> players(
        _leaderboard.begin(), _leaderboard.end());

    //Сортировка списка.
    // Вкачестве функции сравнения передаем лямбда-выражение (функцию без имени, обьявляйму "на месе")
    std::sort(players.begin(), players.end(), [](const auto& a, const auto& b) {
        if (a.second == b.second) {
            return a.first < b.first;
        }
        return a.second > b.second;
        });

    std::size_t count = players.size();
    if (n > 0) {
        count = std::min(count, static_cast<std::size_t>(n));
    }

    for (std::size_t i = 0; i < count; ++i) {
        const auto& [name, rating] = players[i];
        std::cout << i + 1 << ". " << name << " — " << rating << '\n';
    }
}

float TopScores::GetRating(const std::string& name) {

    //try_emplace возвращает пару из итератора и флага
    //.first даёт итератор
    //->second это тоже самое что (*it).second
    //Итератор указывает на запись в словаре, его разыменование дает пару имя + рейтинг, .second дает рейтинг
    return _leaderboard.try_emplace(name, 1000.0f).first->second;
}


bool TopScores::ApplyMatchResult(const std::string& winner, const std::string& loser) {
    if (winner == loser) {
        return false;
    }

    //constexpr означает, что значение константы должно быть известно во время компиляции.
    constexpr double kFactor = 32.0;

    const double winnerRating = GetRating(winner);
    const double loserRating = GetRating(loser);

    //Математические гремлины считают рейтинг
    const double expectedWin =
        1.0 / (1.0 + std::pow(10.0, (loserRating - winnerRating) / 400.0));
    const double change = kFactor * (1.0 - expectedWin);

    SetRating(winner, static_cast<float>(winnerRating + change));
    SetRating(loser, static_cast<float>(loserRating - change));

    return true;
}


TopScores::TopScores(const std::filesystem::path& path) {
    std::ifstream file(path);

    if (!file) {
        if (!std::filesystem::exists(path)) {
            return; // Первый запуск, таблица пока пустая.
        }

        throw std::runtime_error("Не удалось открыть файл рейтингов");
    }

    std::string line;

    //while проверяет условие,
    // это вызывает getline и перезаписывает строку, вызов в теле цикла не нужен.
    // когда курсор будет на последней строке, getline при приведении типа вернет false и цикл прервется.
    // Очень красиво!
    while (std::getline(file, line)) {
        //созжает поток чтения из строки
        std::istringstream row(line);

        //Как и в прошлый раз, устанавливаем локаль для потока
        row.imbue(std::locale::classic());

        std::string name;
        float score = 0.0f;
        std::string extra;

        //пытаемся из потока прочитать name и score,
        // если поток ломается или строки неверно отформатированы, выкидываем ошибку
        if (!(row >> std::quoted(name) >> score) || (row >> extra)) {
            throw std::runtime_error("Неверная запись в файле рейтингов");
        }

        _leaderboard.insert_or_assign(name, score);
    }

    //file.bad() проверяет, зафиксировал ли поток серьёзную ошибку, например сбой при чтении.
    //file.eof() проверяет, достиг ли поток конца файла.
    //Если возникла ошибка чтения или мы не дошли до конца -- выкидываем ошибку
    if (file.bad() || !file.eof()) {
        throw std::runtime_error("Не удалось дочитать файл рейтингов");
    }
}

bool TopScores::SaveToFile(const std::filesystem::path& path) const {
    //Делаем копию пути и открываем временный файл
    //Временный файл защитит основной от потери информации если запись неудаться,
    //например, прямо во время записи кончиться место на диске
    std::filesystem::path tempPath = path;
    tempPath += ".tmp";

    std::ofstream file(tempPath);
    if (!file) {
        return false;
    }
    //Задаем локаль (формат записи)для всего потока
    file.imbue(std::locale::classic());
    //Устанавливает для всего потока правило: округлять число 9 значащих цифр
    file << std::setprecision(std::numeric_limits<float>::max_digits10);

    //цикл проходится по каждой паре ключ-значение в словаре и делает запись
    for (const auto& [name, score] : _leaderboard) {

        //quoted(name) возвращает объект, который при передаче в поток
        // записывает имя в двойных кавычках.
        file << std::quoted(name) << ' ' << score << '\n';
    }

    //Закрытие файда сбрасывает буффер потока
    file.close();

    std::error_code error;

    //Проверяем что запись и закрытие файла произошли без ошибок
    if (file) {

        //Пробуем заменить файл сохранения временным файлом.
        //В случае неудачи в error запишется ошибка
        std::filesystem::rename(tempPath, path, error);

        //если ошибок нет возвращаем true успешная запись
        if (!error) {
            return true;
        }
    }

    //При неудачной замене временный файл удаляется и возвращается false
    std::filesystem::remove(tempPath, error);
    return false;
}

void TopScores::SetRating(const std::string& name, float score) {
    _leaderboard.insert_or_assign(name, score);
}
