#pragma once
#include "Entity.hpp"
#include "PowerUp.hpp"

const int kMultishotPowerupRadius = 16;
const int kMultishotDurationMs = 5000;
const int kMultishotPowerupActiveTimeMs = 10000;

class MultiShotPowerUp : public PowerUp
{
public:
    MultiShotPowerUp(const point_2d &pos);

    void ApplyTo(Player &player) override;
};