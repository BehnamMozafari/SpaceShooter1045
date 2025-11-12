#pragma once
#include "Enemy.hpp"
#include "Player.hpp"

const double kHomingEnemyRotationSpeed = 1.5;

class HomingEnemy : public Enemy
{
private:
    Player *target_;
    double turn_rate_;

public:
    HomingEnemy(const point_2d &pos, Player *player_target, double turn_rate = kHomingEnemyRotationSpeed);

    void Update() override;
};
