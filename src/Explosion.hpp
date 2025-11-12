#pragma once
#include "splashkit.h"

const int kExplosionFrameWidth = 75;
const int kExplosionFrameHeight = 75;

class Explosion
{
private:
    point_2d position_;
    bitmap explosion_bmp_;
    animation_script explosion_script_;
    animation explosion_anim_;
    drawing_options draw_options_;
    bool active_;

public:
    Explosion(const point_2d &pos);

    void Update();
    void Draw();
    bool IsActive() { return active_; }
    point_2d GetPosition() { return position_; }
};
