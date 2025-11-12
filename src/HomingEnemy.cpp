#include "HomingEnemy.hpp"
#include "splashkit.h"
#include <cmath>

HomingEnemy::HomingEnemy(const point_2d &pos, Player *player_target, double turn_rate)
    : Enemy(pos, 90.0)
{
    this->turn_rate_ = turn_rate;
    this->target_ = player_target;
    if (!bitmap_named("homing_enemy"))
    {
        load_bitmap("homing_enemy", "homing_enemy.png");
    }
    sprite_ = bitmap_named("homing_enemy");
}

void HomingEnemy::Update()
{
    if (!IsActive())
        return;

    point_2d player_pos = target_->GetPosition();
    double dx = player_pos.x - position_.x;
    double dy = player_pos.y - position_.y;
    double desired_angle = atan2(dy, dx) * 180.0 / M_PI;

    double angle_diff = desired_angle - rotation_;
    if (angle_diff > 180)
        angle_diff -= 360;
    if (angle_diff < -180)
        angle_diff += 360;
    rotation_ += (angle_diff > 0 ? turn_rate_ : -turn_rate_);

    velocity_ = vector_from_angle(rotation_, kEnemySpeed);

    AutoMovingEntity::Update();

    Fire();
    UpdateBullets();
}
