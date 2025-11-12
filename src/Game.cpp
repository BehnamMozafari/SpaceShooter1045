#include "Game.hpp"
#include "splashkit.h"
#include "utils.hpp"
#include "PowerUpFactory.hpp"
#include "EnemyFactory.hpp"

using std::to_string;

Game::Game()
{
    player_start_pos_ = {kScreenWidth / 2 - 200, kScreenHeight - 250};
    player_ = new Player(player_start_pos_);
    leaderboard_ = new Leaderboard();
    state_ = GameState::kMenu;
    score_ = 0;
    high_score_ = 0;
    rock_spawn_timer_ = create_timer("rock_spawn_timer");
    enemy_spawn_timer_ = create_timer("enemy_spawn_timer");
    power_up_spawn_timer_ = create_timer("powerup_spawn_timer");
    body_font_ = LoadBodyFont();
    LoadBitmaps();
    LoadAllSounds();
}

Game::~Game()
{
    delete player_;
    delete leaderboard_;

    for (Enemy *e : enemies_)
    {
        delete e;
    }

    for (Rock *r : rocks_)
    {
        delete r;
    }

    for (PowerUp *p : power_ups_)
    {
        delete p;
    }
}

void Game::LoadBitmaps()
{
    if (!bitmap_named("background"))
    {
        load_bitmap("background", "background.png");
    }

    if (!bitmap_named("main_menu"))
    {
        load_bitmap("main_menu", "mainmenu.png");
    }

    if (!bitmap_named("game_over"))
    {
        load_bitmap("game_over", "gameover.png");
    }

    game_over_ = bitmap_named("game_over");

    main_menu_ = bitmap_named("main_menu");

    background_ = bitmap_named("background");
}

void Game::Run()
{
    open_window("Space Shooter 1045", kScreenWidth, kScreenHeight);

    play_music(music_named(kBackgroundMusic), 100, 0.5);

    while (!quit_requested())
    {
        process_events();

        switch (state_)
        {
        case GameState::kMenu:
            ShowMenu();
            break;
        case GameState::kPlaying:
            Update();
            Draw();
            break;
        case GameState::kGameOver:
            ShowGameOver();
            break;
        case GameState::kLeaderboard:
            ShowLeaderboard();
            break;
        }

        refresh_screen(60);
    }
}

void Game::StartGame()
{
    Reset();
    state_ = GameState::kPlaying;
}

void Game::Reset()
{
    player_->Reset();
    enemies_.clear();
    rocks_.clear();
    power_ups_.clear();
    score_ = 0;
}

void Game::Update()
{
    player_->Update();

    for (Enemy *enemy : enemies_)
    {
        enemy->Update();
    }

    for (Rock *rock : rocks_)
    {
        rock->Update();
    }

    for (PowerUp *powerUp : power_ups_)
    {
        powerUp->Update();
    }

    for (Explosion *explosion : explosions_)
    {
        explosion->Update();
    }

    if (CheckSpawnRock())
    {
        SpawnRock();
    }

    if (CheckSpawnEnemy())
    {
        SpawnEnemy();
    }

    if (CheckSpawnPowerUp())
    {
        SpawnPowerUp();
    }

    CheckCollisions();

    RemoveEntities();

    if (player_->GetLives() <= 0)
    {
        leaderboard_->AddScore("PLAYER", score_);
        play_sound_effect(kGameOverSound, 1.5);
        state_ = GameState::kGameOver;
    }
}

void Game::Draw()
{
    clear_screen(COLOR_BLACK);
    draw_bitmap(background_, 0, 0);

    player_->Draw();

    for (Rock *rock : rocks_)
    {
        rock->Draw();
    }

    for (Enemy *enemy : enemies_)
    {
        enemy->Draw();
    }

    for (PowerUp *powerUp : power_ups_)
    {
        powerUp->Draw();
    }

    for (Explosion *explosion : explosions_)
    {
        explosion->Draw();
    }

    draw_text("Score: " + std::to_string(score_), COLOR_WHITE, body_font_, 20, 10, 10);
    draw_text("Lives: " + std::to_string(player_->GetLives()), COLOR_WHITE, body_font_, 20, 10, 50);
    draw_text("PowerUps: ", COLOR_WHITE, body_font_, 20, 10, 90);

    int iconX = 160;
    int iconY = 83;
    int iconSpacing = 40;

    for (const ActivePowerUp &ap : player_->GetActivePowerUps())
    {
        if (ap.icon != nullptr)
        {
            fill_circle(COLOR_NAVY, iconX + bitmap_width(ap.icon) / 2, iconY + bitmap_height(ap.icon) / 2, bitmap_width(ap.icon) / 2 + 2);
            draw_bitmap(ap.icon, iconX, iconY);
            iconX += iconSpacing;
        }
    }
}

void Game::ShowMenu()
{
    clear_screen(COLOR_BLACK);
    draw_bitmap(main_menu_, 0, 0);

    if (key_typed(SPACE_KEY))
    {
        StartGame();
    }

    if (key_typed(L_KEY))
    {
        state_ = GameState::kLeaderboard;
    }
}

void Game::ShowGameOver()
{
    clear_screen(COLOR_BLACK);
    draw_bitmap(game_over_, 0, 0);

    string score_text = "Score: " + to_string(score_);
    int text_width_val = text_width(score_text, body_font_, 30);
    int x = (kScreenWidth - text_width_val) / 2;
    int y = kScreenHeight / 2 + 50;

    draw_text(score_text, COLOR_WHITE, body_font_, 30, x, y);

    if (key_typed(SPACE_KEY))
    {
        state_ = GameState::kMenu;
    }
}

void Game::ShowLeaderboard()
{
    clear_screen(COLOR_BLACK);
    draw_bitmap(background_, 0, 0);
    leaderboard_->Draw();

    if (key_typed(SPACE_KEY))
    {
        state_ = GameState::kMenu;
    }
}

bool Game::CheckSpawnEnemy()
{
    if (timer_ticks(enemy_spawn_timer_) == 0)
    {
        start_timer(enemy_spawn_timer_);
    }
    else if (timer_ticks(enemy_spawn_timer_) > rnd(kMinEnemySpawnInterval - score_ / 2, kMaxEnemySpawnInterval - score_ / 2))
    {
        reset_timer(enemy_spawn_timer_);
        return true;
    }
    return false;
}

void Game::SpawnEnemy()
{
    Enemy *newEnemy = EnemyFactory::CreateRandomEnemy(player_);
    enemies_.push_back(newEnemy);
}

bool Game::CheckSpawnRock()
{
    if (timer_ticks(rock_spawn_timer_) == 0)
    {
        start_timer(rock_spawn_timer_);
    }
    else if (timer_ticks(rock_spawn_timer_) > rnd(kMinRockSpawnInterval - score_ / 3, kMaxRockSpawnInterval - score_ / 3))
    {
        reset_timer(rock_spawn_timer_);
        return true;
    }
    return false;
}

void Game::SpawnRock()
{
    int side = rnd(3);
    double speed = rnd(kRockMinSpeed, kRockMaxSpeed);
    point_2d pos;
    double rotation;

    switch (side)
    {
    case 0: // Top
        pos = {(double)rnd(kScreenWidth), -100};
        rotation = rnd(70, 110);
        break;
    case 1: // Left
        pos = {-100, (double)rnd(kScreenHeight)};
        rotation = rnd(-20, 20);
        break;
    case 2: // Right
        pos = {kScreenWidth + 100, (double)rnd(kScreenHeight)};
        rotation = rnd(160, 200);
        break;
    }

    Rock *newRock = new Rock(pos, rotation, speed);
    rocks_.push_back(newRock);
}

bool Game::CheckSpawnPowerUp()
{
    if (timer_ticks(power_up_spawn_timer_) == 0)
    {
        start_timer(power_up_spawn_timer_);
    }
    else if (timer_ticks(power_up_spawn_timer_) > rnd(kMinPowerUpSpawnInterval, kMaxPowerUpSpawnInterval))
    {
        reset_timer(power_up_spawn_timer_);
        return true;
    }
    return false;
}

void Game::SpawnPowerUp()
{
    PowerUp *newPowerUp = PowerUpFactory::CreateRandomPowerUp();
    power_ups_.push_back(newPowerUp);
}

void Game::CheckCollisions()
{
    std::vector<Bullet *> playerBullets = player_->GetBullets();

    // player bullets vs enemies and rocks
    for (Bullet *bullet : playerBullets)
    {
        if (!bullet->IsActive())
            continue;

        // enemies
        for (Enemy *enemy : enemies_)
        {
            if (!enemy->IsActive())
                continue;

            if (bullet->Collided(enemy))
            {
                bullet->OnCollide(enemy);
                enemy->OnCollide(bullet);
                explosions_.push_back(new Explosion(enemy->GetPosition()));
                score_ += 100;
            }
        }

        // rocks
        for (Rock *rock : rocks_)
        {
            if (!rock->IsActive())
                continue;

            if (bullet->Collided(rock))
            {
                bullet->OnCollide(rock);
                rock->OnCollide(bullet);
                explosions_.push_back(new Explosion(rock->GetPosition()));
                score_ += 50;
            }
        }
    }

    // enemies vs player
    for (Enemy *enemy : enemies_)
    {
        if (!player_->IsActive())
            break;

        std::vector<Bullet *> enemyBullets = enemy->GetBullets();

        for (Bullet *enemyBullet : enemyBullets)
        {
            if (!enemyBullet->IsActive())
                continue;

            if (!player_->IsActive())
                break;

            if (enemyBullet->Collided(player_))
            {
                enemyBullet->OnCollide(player_);
                player_->OnCollide(enemyBullet);
            }
        }

        if (!enemy->IsActive())
            continue;

        if (enemy->Collided(player_))
        {
            enemy->OnCollide(player_);
            player_->OnCollide(enemy);
            explosions_.push_back(new Explosion(enemy->GetPosition()));
            score_ += 100;
        }
    }

    // rocks vs player
    for (Rock *rock : rocks_)
    {
        if (!rock->IsActive())
            continue;
        if (!player_->IsActive())
            break;

        if (rock->Collided(player_))
        {
            rock->OnCollide(player_);
            player_->OnCollide(rock);
            explosions_.push_back(new Explosion(rock->GetPosition()));
            score_ += 50;
        }
    }

    // powerups vs player
    for (PowerUp *powerUp : power_ups_)
    {
        if (!powerUp->IsActive())
            continue;
        if (!player_->IsActive())
            break;
        if (powerUp->Collided(player_))
        {
            powerUp->OnCollide(player_);
        }
    }
}

void Game::RemoveEntities()
{
    RemoveInactiveEntities<Enemy>(enemies_);
    RemoveInactiveEntities<Rock>(rocks_);
    RemoveInactiveEntities<PowerUp>(power_ups_);
    RemoveInactiveEntities<Explosion>(explosions_);
}