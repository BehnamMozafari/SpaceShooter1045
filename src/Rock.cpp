#include "Rock.hpp"
#include "splashkit.h"

Rock::Rock(const point_2d &pos, double rotation, double speed)
    : AutoMovingEntity(pos, rotation, speed, kRockBitmapRadius)
{
    if (!bitmap_named("rock"))
    {
        load_bitmap("rock", "rock.png");
    }

    rock_bitmap_ = bitmap_named("rock");
    sprite_ = rock_bitmap_;
    rotation_ = rotation;
}

void Rock::Draw()
{
    draw_bitmap(sprite_,
                position_.x - bitmap_width(sprite_) / 2,
                position_.y - bitmap_height(sprite_) / 2,
                option_rotate_bmp(rotation_));
}

void Rock::OnCollide(Entity *other)
{
    play_sound_effect(kExplosionSound);
    this->Deactivate();
}
