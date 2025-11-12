#pragma once
#include "Entity.hpp"
#include "PowerUp.hpp"

const int kShieldPowerUpRadius = 16;
const int kShieldDurationMs = 5000;
const int kShieldPowerUpActiveTimeMs = 10000;

class ShieldPowerUp : public PowerUp
{
public:
    ShieldPowerUp(const point_2d &position);

    void ApplyTo(Player &player) override;
};
