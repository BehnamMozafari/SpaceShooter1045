#include "RotatingEnemy.hpp"
#include "splashkit.h"
#include <cmath>

RotatingEnemy::RotatingEnemy(const point_2d &pos, double rotation_speed)
    : Enemy(pos, 90.0, kRotatingEnemyFireRate)
{
    rotation_speed_ = rotation_speed;

    if (!bitmap_named("rotating_enemy"))
    {
        load_bitmap("rotating_enemy", "rotating_enemy.png");
    }
    sprite_ = bitmap_named("rotating_enemy");
}

void RotatingEnemy::Update()
{
    if (!IsActive())
        return;

    rotation_ += rotation_speed_;
    if (rotation_ > 360)
        rotation_ -= 360;

    Enemy::Update();
}
