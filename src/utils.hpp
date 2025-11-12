#pragma once

#include "splashkit.h"

const int kScreenWidth = 1000;
const int kScreenHeight = 600;

const int kTextGap = 20;

const double kRockMinSpeed = 1.0;
const double kRockMaxSpeed = 3.0;
const int kMinRockSpawnInterval = 2000;
const int kMaxRockSpawnInterval = 5000;

const int kMinEnemySpawnInterval = 3000;
const int kMaxEnemySpawnInterval = 6000;

const int kMinPowerUpSpawnInterval = 6000;
const int kMaxPowerUpSpawnInterval = 12000;

const double kDegToRad = M_PI / 180.0;
const double kRotOffset = 90.0;

const std::string kPlayerShootSound = "player_shoot";
const std::string kEnemyShootSound = "enemy_shoot";
const std::string kExplosionSound = "explosion";
const std::string kGameOverSound = "game_over";
const std::string kBackgroundMusic = "background_music";
const std::string kPowerUpSound = "powerup";

bool IsOffScreen(const point_2d &position, double screen_width, double screen_height);

std::string GenerateUuid();

void LoadAllSounds();

font LoadBodyFont();

template <typename T>
void RemoveInactiveEntities(std::vector<T *> &entities)
{
    entities.erase(
        std::remove_if(entities.begin(), entities.end(), [](T *entity)
                       {
                           if (!entity->IsActive() || 
                               IsOffScreen(entity->GetPosition(), kScreenWidth, kScreenHeight))
                           {
                               delete entity;
                               return true;
                           }
                           return false; }),
        entities.end());
}