#include "Bullet.hpp"
#include "splashkit.h"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Rock.hpp"

Bullet::Bullet(const point_2d &position, double rotation, bool from_player)
    : AutoMovingEntity(position, rotation, kBulletSpeed, kBulletBitmapRadius)
{
    from_player_ = from_player;

    if (!bitmap_named("bullet"))
    {
        load_bitmap("bullet", "bullet.png");
    }
    if (!bitmap_named("enemy_bullet"))
    {
        load_bitmap("enemy_bullet", "enemybullet.png");
    }

    if (from_player_)
    {
        sprite_ = bitmap_named("bullet");
    }
    else
    {
        sprite_ = bitmap_named("enemy_bullet");
    }

    draw_opts_ = option_rotate_bmp(rotation + kRotOffset);
}

void Bullet::Draw()
{
    draw_bitmap(sprite_,
                position_.x - bitmap_width(sprite_) / 2.0,
                position_.y - bitmap_height(sprite_) / 2.0,
                draw_opts_);
}

void Bullet::OnCollide(Entity *other)
{
    // If bullet and entity are from the same side, do nothing
    if (from_player_ && other->IsPlayer())
        return;

    if (!from_player_ && !other->IsPlayer())
        return;

    // All other collisions (e.g., player bullet hits enemy)
    this->Deactivate();
}
