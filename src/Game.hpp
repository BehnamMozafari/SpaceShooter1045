#pragma once
#include "splashkit.h"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Rock.hpp"
#include "Bullet.hpp"
#include "PowerUp.hpp"
#include "Leaderboard.hpp"
#include "Explosion.hpp"
#include <vector>
#include <string>

enum class GameState
{
    kMenu,
    kPlaying,
    kGameOver,
    kLeaderboard
};

class Game
{
private:
    Player *player_;
    std::vector<Enemy *> enemies_;
    std::vector<Rock *> rocks_;
    std::vector<PowerUp *> power_ups_;
    std::vector<Explosion *> explosions_;
    Leaderboard *leaderboard_;
    point_2d player_start_pos_;
    timer rock_spawn_timer_;
    timer enemy_spawn_timer_;
    timer power_up_spawn_timer_;
    bitmap background_;
    bitmap main_menu_;
    bitmap game_over_;
    font body_font_;

    GameState state_;
    int score_;
    int high_score_;

    void LoadBitmaps();
    void StartGame();
    void Reset();
    void Update();
    void Draw();
    bool CheckSpawnEnemy();
    void SpawnEnemy();
    bool CheckSpawnRock();
    void SpawnRock();
    bool CheckSpawnPowerUp();
    void SpawnPowerUp();
    void CheckCollisions();
    void RemoveEntities();

    void ShowMenu();
    void ShowGameOver();
    void ShowLeaderboard();

public:
    Game();
    ~Game();

    void Run();
};
