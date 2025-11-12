#pragma once
#include "Enemy.hpp"

const double kRotatingEnemyRotationSpeed = 3.0;
const double kRotatingEnemyFireRate = 400;

class RotatingEnemy : public Enemy
{
private:
    double rotation_speed_;
    int bullet_count_;

public:
    RotatingEnemy(const point_2d &pos, double rotation_speed = kRotatingEnemyRotationSpeed);

    void Update() override;
};
