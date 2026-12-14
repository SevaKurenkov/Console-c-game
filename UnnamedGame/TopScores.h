#pragma once

#include "GameTypes.h"
#include <unordered_map>
#include <string>

// Таблица рекордов.
class TopScores {
private:
	std::unordered_map<std::string, float> _leaderboard;
public:
	bool GetRating(std::string name);
	bool SetRating(std::string name, float score);

	bool Show(int n = 0);
};
