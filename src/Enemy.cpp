#include "Enemy.hpp"
#include "splashkit.h"
#include <cmath>

Enemy::Enemy(const point_2d &position, double rotation, double fire_rate)
    : AutoMovingEntity(position, rotation, kEnemySpeed, kEnemyBitmapRadius), Shooter(fire_rate)
{
    fire_rate_ = fire_rate;

    if (!bitmap_named("enemy"))
    {
        load_bitmap("enemy", "enemy1.png");
    }

    sprite_ = bitmap_named("enemy");

    this->rotation_ = rotation;

    stop_position_ = {
        position_.x + velocity_.x * rnd(kMinEnemyStopDistance, kMaxEnemyStopDistance),
        position_.y + velocity_.y * rnd(kMinEnemyStopDistance, kMaxEnemyStopDistance)};
}

void Enemy::Update()
{
    if (!stopped_)
    {
        AutoMovingEntity::Update();

        if (position_.y >= stop_position_.y && position_.x >= stop_position_.x)
        {
            stopped_ = true;
            velocity_ = {0, 0};
        }
    }

    Fire();

    UpdateBullets();
}

void Enemy::Draw()
{
    draw_bitmap(sprite_,
                position_.x - bitmap_width(sprite_) / 2,
                position_.y - bitmap_height(sprite_) / 2,
                option_rotate_bmp(rotation_ - kRotOffset));

    DrawBullets();
}

void Enemy::OnCollide(Entity *other)
{
    play_sound_effect(kExplosionSound);
    this->Deactivate();
}

void Enemy::Fire()
{
    if (timer_ticks(fire_timer_) > fire_rate_)
    {
        Bullet *new_bullet = new Bullet(position_, rotation_, false);
        bullets_.push_back(new_bullet);
        reset_timer(fire_timer_);
        play_sound_effect(kEnemyShootSound);
    }
}
