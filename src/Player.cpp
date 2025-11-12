#include "Player.hpp"
#include "splashkit.h"
#include <cmath>
#include "utils.hpp"

Player::Player(const point_2d &start_pos)
    : Entity(start_pos, kPlayerBitmapRadius), Shooter(kPlayerFireRate)
{
    if (!bitmap_named("player"))
    {
        load_bitmap("player", "spaceship.png");
    }
    if (!bitmap_named("shielded_player"))
    {
        load_bitmap("shielded_player", "shielded_spaceship.png");
    }

    shielded_sprite_ = bitmap_named("shielded_player");

    sprite_ = bitmap_named("player");

    lives_ = kPlayerStartLives;
    speed_ = kPlayerSpeed;
    rotation_ = 180.0; // looking up by default (in degrees)
}

bool Player::IsPlayer()
{
    return true;
}

void Player::Update()
{
    HandleInput();

    UpdateBullets();

    RemoveExpiredPowerUps();

    if (lives_ <= 0)
    {
        Deactivate();
    }
}

void Player::Draw()
{
    bitmap player_model = IsPowerUpActive(PowerUpType::kShield) ? shielded_sprite_ : sprite_;
    draw_bitmap(player_model,
                position_.x - bitmap_width(player_model) / 2,
                position_.y - bitmap_height(player_model) / 2,
                option_rotate_bmp(rotation_));

    DrawBullets();
}

void Player::HandleInput()
{
    if (key_down(LEFT_KEY) && position_.x > 0)
        position_.x -= speed_;
    if (key_down(RIGHT_KEY) && position_.x < kScreenWidth)
        position_.x += speed_;
    if (key_down(UP_KEY) && position_.y > 0)
        position_.y -= speed_;
    if (key_down(DOWN_KEY) && position_.y < kScreenHeight)
        position_.y += speed_;

    if (key_down(A_KEY))
        rotation_ -= kPlayerRotationSpeed;
    if (key_down(D_KEY))
        rotation_ += kPlayerRotationSpeed;

    if (key_down(SPACE_KEY))
    {
        Fire();
    }
}

void Player::Fire()
{
    if (timer_ticks(fire_timer_) > kPlayerFireRate)
    {
        Bullet *new_bullet = new Bullet(position_, rotation_ + kRotOffset, true);
        if (IsPowerUpActive(PowerUpType::kMultishot))
        {
            Bullet *left_bullet = new Bullet(position_, rotation_ + kRotOffset - kPlayerShotSpreadAngle, true);
            Bullet *right_bullet = new Bullet(position_, rotation_ + kRotOffset + kPlayerShotSpreadAngle, true);
            bullets_.push_back(left_bullet);
            bullets_.push_back(right_bullet);
        }
        bullets_.push_back(new_bullet);
        reset_timer(fire_timer_);
        play_sound_effect(kPlayerShootSound);
    }
}

void Player::OnCollide(Entity *other)
{
    if (IsPowerUpActive(PowerUpType::kShield))
    {
        return;
    }
    play_sound_effect(kExplosionSound);
    lives_--;
    ResetPosition();
}

void Player::ResetPosition()
{
    position_.x = kScreenWidth / 2;
    position_.y = kScreenHeight - 100;
    rotation_ = 180.0;
}

void Player::Reset()
{
    lives_ = kPlayerStartLives;
    bullets_.clear();
    active_power_ups_.clear();
    ResetPosition();
}

void Player::AddPowerUp(PowerUpType type, int duration_ms, bitmap icon)
{
    for (ActivePowerUp &ap : active_power_ups_)
    {
        if (ap.type == type)
        {
            reset_timer(ap.powerup_timer);
            ap.duration_ms = duration_ms;
            return;
        }
    }

    timer t = create_timer(GenerateUuid());
    start_timer(t);

    ActivePowerUp new_power_up = {type, t, duration_ms, icon};
    active_power_ups_.push_back(new_power_up);
}

bool Player::IsPowerUpActive(PowerUpType type)
{
    for (ActivePowerUp &ap : active_power_ups_)
    {
        if (ap.type == type && timer_ticks(ap.powerup_timer) < ap.duration_ms)
        {
            return true;
        }
    }
    return false;
}

void Player::RemoveExpiredPowerUps()
{
    active_power_ups_.erase(
        std::remove_if(active_power_ups_.begin(), active_power_ups_.end(), [](const ActivePowerUp &ap)
                       { return timer_ticks(ap.powerup_timer) >= ap.duration_ms; }),
        active_power_ups_.end());
}
