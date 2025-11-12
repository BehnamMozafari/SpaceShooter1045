#include "ExtraLifePowerUp.hpp"
#include "splashkit.h"
#include "utils.hpp"
#include "Player.hpp"

ExtraLifePowerUp::ExtraLifePowerUp(const point_2d &pos)
    : PowerUp(pos, kLifePowerupRadius, kLifePowerupActiveTimeMs)
{
    if (!bitmap_named("extra_life_powerup"))
        load_bitmap("extra_life_powerup", "extra_life_powerup.png");

    sprite_ = bitmap_named("extra_life_powerup");
}

void ExtraLifePowerUp::ApplyTo(Player &player)
{
    player.AddLife();
}
