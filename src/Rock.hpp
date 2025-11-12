#pragma once
#include "AutoMovingEntity.hpp"

const double kRockBitmapRadius = 35.0;

class Rock : public AutoMovingEntity
{
private:
    bitmap rock_bitmap_;

public:
    Rock(const point_2d &pos, double rotation, double speed);

    void Draw() override;
    void OnCollide(Entity *other) override;
};
