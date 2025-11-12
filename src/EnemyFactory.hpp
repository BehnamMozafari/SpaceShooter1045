#pragma once
#include "Enemy.hpp"
#include "HomingEnemy.hpp"
#include "RotatingEnemy.hpp"
#include "splashkit.h"
#include <random>

class EnemyFactory
{
public:
    static Enemy *CreateRandomEnemy(Player *player_target);
};