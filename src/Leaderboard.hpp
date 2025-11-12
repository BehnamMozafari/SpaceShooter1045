#pragma once
#include "splashkit.h"
#include <string>
#include <vector>

struct ScoreEntry
{
    std::string name;
    int score;
};

class Leaderboard
{
private:
    std::vector<ScoreEntry> entries_;
    std::string file_path_;
    font leaderboard_font_;

public:
    Leaderboard(std::string path = "leaderboard.json");

    void Load();
    void Save();

    void AddScore(std::string name, int score);
    void Draw();

    const std::vector<ScoreEntry> &GetEntries() { return entries_; }
};
