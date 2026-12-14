#pragma once

#include "GameSession.h"
#include <filesystem>
#include <optional>

class SaveManager {
public:
    static bool Save(const GameSession& game,
        const std::filesystem::path& path = "savegame.txt");

    //std::optional<T> — тип, который может содержать одно значение типа T или быть пустым
    static std::optional<GameSessionData> Load(
        const std::filesystem::path& path = "savegame.txt");
};