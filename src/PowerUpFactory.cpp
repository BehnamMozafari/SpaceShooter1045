#include "PowerUpFactory.hpp"
#include "splashkit.h"
#include "utils.hpp"

PowerUp *PowerUpFactory::CreateRandomPowerUp()
{
    int type = rnd(0, 2);
    point_2d pos = {
        static_cast<double>(rnd(50, kScreenWidth - 50)),
        static_cast<double>(rnd(50, kScreenHeight - 50))};

    switch (type)
    {
    case 0:
        return new ShieldPowerUp(pos);
    case 1:
        return new MultiShotPowerUp(pos);
    case 2:
        return new ExtraLifePowerUp(pos);
    default:
        return nullptr;
    }
}