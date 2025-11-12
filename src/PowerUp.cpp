#include "PowerUp.hpp"
#include "splashkit.h"
#include "utils.hpp"
#include "Player.hpp"

PowerUp::PowerUp(const point_2d &pos, double radius, int active_duration)
    : Entity(pos, radius)
{
    active_timer_ = create_timer(GenerateUuid());
    start_timer(active_timer_);

    active_duration_ = active_duration;
}

void PowerUp::Update()
{
    if (timer_ticks(active_timer_) >= active_duration_)
    {
        Deactivate();
    }
}

void PowerUp::Draw()
{
    draw_bitmap(sprite_,
                position_.x - bitmap_width(sprite_) / 2,
                position_.y - bitmap_height(sprite_) / 2);
}

void PowerUp::OnCollide(Entity *other)
{
    if (other->IsPlayer())
    {
        play_sound_effect(kPowerUpSound);
        Player *player = dynamic_cast<Player *>(other);
        if (player)
        {
            ApplyTo(*player);
        }
        this->Deactivate();
    }
}