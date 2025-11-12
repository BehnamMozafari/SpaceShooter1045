#pragma once
#include "Bullet.hpp"
#include "utils.hpp"
#include <vector>

class Shooter
{
protected:
    std::vector<Bullet *> bullets_;
    timer fire_timer_;
    double fire_rate_;

    virtual void Fire() = 0;

    void UpdateBullets();

    void DrawBullets();

public:
    Shooter(double fire_rate);

    virtual ~Shooter();

    std::vector<Bullet *> &GetBullets() { return bullets_; }
};
