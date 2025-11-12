#pragma once
#include "PowerUp.hpp"
#include "ShieldPowerUp.hpp"
#include "MultiShotPowerUp.hpp"
#include "ExtraLifePowerUp.hpp"
#include <random>

class PowerUpFactory
{
public:
    static PowerUp *CreateRandomPowerUp();
};