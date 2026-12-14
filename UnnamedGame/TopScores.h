#pragma once

#include "GameTypes.h"
#include <unordered_map>
#include <string>
#include <filesystem>

// Таблица рекордов.
class TopScores {
private:
	std::unordered_map<std::string, float> _leaderboard;
public:

	//explicit запрещает компилятору неявно превращать путь в объект TopScores
	explicit TopScores(const std::filesystem::path& path = "topscores.txt");

	float GetRating(const std::string& name);
	bool ApplyMatchResult(const std::string& winner, const std::string& loser);
	void SetRating(const std::string& name, float score);

	bool SaveToFile(const std::filesystem::path& path = "topscores.txt") const;

	void Show(int n = 0) const;
};
