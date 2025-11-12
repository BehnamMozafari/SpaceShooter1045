#pragma once
#include "Shooter.hpp"
#include "AutoMovingEntity.hpp"
#include "Bullet.hpp"
#include <vector>

const int kEnemyFireRate = 1000;
const double kEnemyBitmapRadius = 25.0;
const double kEnemySpeed = 2.0;
const int kMinEnemyStopDistance = 100;
const int kMaxEnemyStopDistance = 300;

class Enemy : public AutoMovingEntity, public Shooter
{
private:
    point_2d stop_position_;
    bool stopped_ = false;
    double fire_rate_;

protected:
    void Fire() override;

public:
    Enemy(const point_2d &position, double rotation, double fire_rate = kEnemyFireRate);

    void Update() override;
    void Draw() override;
    void OnCollide(Entity *other) override;

    bool IsStopped() const { return stopped_; }
};
