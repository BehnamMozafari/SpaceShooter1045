#include "Leaderboard.hpp"
#include <algorithm>
#include "utils.hpp"

using std::to_string;

Leaderboard::Leaderboard(std::string path)
{
    file_path_ = path;
    leaderboard_font_ = LoadBodyFont();
    Load();
}

void Leaderboard::Load()
{
    json j = json_from_file(file_path_);
    int count = json_count_keys(j);

    entries_.clear();
    for (int i = 0; i < count; i++)
    {
        std::string key = "score" + to_string(i);
        if (json_has_key(j, key))
        {
            json entry_json = json_read_object(j, key);
            ScoreEntry entry;
            entry.name = json_read_string(entry_json, "name");
            entry.score = json_read_number(entry_json, "score");
            entries_.push_back(entry);
            free(entry_json);
        }
    }

    free(j);
}

void Leaderboard::Save()
{
    json j = create_json();

    for (int i = 0; i < (int)entries_.size(); i++)
    {
        json entry_json = create_json();
        json_set_string(entry_json, "name", entries_[i].name);
        json_set_number(entry_json, "score", entries_[i].score);

        std::string key = "score" + to_string(i);
        json_set_object(j, key, entry_json);
        free(entry_json);
    }

    json_to_file(j, file_path_);
    free(j);
}

void Leaderboard::AddScore(std::string name, int score)
{
    entries_.push_back({name, score});
    std::sort(entries_.begin(), entries_.end(),
              [](ScoreEntry &a, ScoreEntry &b)
              {
                  return a.score > b.score;
              });

    if (entries_.size() > 10)
        entries_.resize(10);

    Save();
}

void Leaderboard::Draw()
{
    int kTotalRows = 10;
    int kRowSpacing = 50;
    int kTitleSize = 50;
    int kTextSize = 20;

    int total_height = kTitleSize + kRowSpacing * kTotalRows;

    int start_x = kScreenWidth / 2;
    int start_y = (kScreenHeight - total_height) / 2;

    std::string title = "TOP  10  SCORES";
    int title_width = text_width(title, leaderboard_font_, kTitleSize);
    draw_text(title, COLOR_SKY_BLUE, leaderboard_font_, kTitleSize,
              start_x - title_width / 2, start_y);

    for (int i = 0; i < kTotalRows; i++)
    {
        std::string row_text;

        if (i < (int)entries_.size())
            row_text = to_string(i + 1) + ". " + entries_[i].name + " - " +
                       to_string(entries_[i].score);
        else
            row_text = to_string(i + 1) + ". ---";

        int txt_width = text_width(row_text, leaderboard_font_, kTextSize);
        draw_text(row_text, COLOR_WHITE, leaderboard_font_, kTextSize,
                  start_x - txt_width / 2, start_y + (i + 1.5) * kRowSpacing);
    }
}
