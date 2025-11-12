#pragma once
#include "AutoMovingEntity.hpp"

const double kBulletSpeed = 10.0;
const double kBulletBitmapRadius = 5.0;

class Bullet : public AutoMovingEntity
{
private:
    bool from_player_;

public:
    Bullet(const point_2d &position, double rotation, bool from_player);

    void Draw() override;
    void OnCollide(Entity *other) override;

    bool FromPlayer() const { return from_player_; }
};
