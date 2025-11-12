#include "ShieldPowerUp.hpp"
#include "splashkit.h"
#include "utils.hpp"
#include "Player.hpp"

ShieldPowerUp::ShieldPowerUp(const point_2d &position)
    : PowerUp(position, kShieldPowerUpRadius, kShieldPowerUpActiveTimeMs)
{
    if (!bitmap_named("shield_powerup"))
        load_bitmap("shield_powerup", "shield_powerup.png");

    sprite_ = bitmap_named("shield_powerup");
}

void ShieldPowerUp::ApplyTo(Player &player)
{
    player.AddPowerUp(PowerUpType::kShield, kShieldDurationMs, sprite_);
}
