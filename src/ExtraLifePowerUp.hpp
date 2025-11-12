#pragma once
#include "Entity.hpp"
#include "PowerUp.hpp"

const int kLifePowerupRadius = 16;
const int kLifePowerupActiveTimeMs = 10000;

class ExtraLifePowerUp : public PowerUp
{
public:
    ExtraLifePowerUp(const point_2d &pos);

    void ApplyTo(Player &player) override;
};
