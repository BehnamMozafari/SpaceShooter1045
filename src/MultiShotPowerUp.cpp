#include "MultiShotPowerUp.hpp"
#include "splashkit.h"
#include "Player.hpp"

MultiShotPowerUp::MultiShotPowerUp(const point_2d &pos)
    : PowerUp(pos, kMultishotPowerupRadius, kMultishotPowerupActiveTimeMs)
{
    if (!bitmap_named("multishot_powerup"))
        load_bitmap("multishot_powerup", "multishot_powerup.png");

    sprite_ = bitmap_named("multishot_powerup");
}

void MultiShotPowerUp::ApplyTo(Player &player)
{
    player.AddPowerUp(PowerUpType::kMultishot, kMultishotDurationMs, sprite_);
}
