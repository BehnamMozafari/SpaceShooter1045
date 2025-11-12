#include "Explosion.hpp"
#include "splashkit.h"

Explosion::Explosion(const point_2d &pos)
{
    this->position_ = pos;
    this->active_ = true;

    if (!bitmap_named("explosion"))
    {
        load_bitmap("explosion", "explosion.png");
        bitmap_set_cell_details(bitmap_named("explosion"), kExplosionFrameWidth, kExplosionFrameHeight, 6, 1, 6);
    }

    if (!animation_script_named("explosion_script"))
    {
        load_animation_script("explosion_script", "explosion.txt");
    }

    explosion_bmp_ = bitmap_named("explosion");
    explosion_script_ = animation_script_named("explosion_script");
    explosion_anim_ = create_animation(explosion_script_, "explode");
    draw_options_ = option_with_animation(explosion_anim_);
}

void Explosion::Update()
{
    update_animation(explosion_anim_);
    if (animation_ended(explosion_anim_))
    {
        active_ = false;
    }
}

void Explosion::Draw()
{
    if (!active_)
        return;

    draw_bitmap(explosion_bmp_,
                position_.x - bitmap_cell_width(explosion_bmp_) / 2,
                position_.y - bitmap_cell_height(explosion_bmp_) / 2,
                draw_options_);
}
