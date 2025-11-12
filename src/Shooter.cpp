#include "Shooter.hpp"

Shooter::Shooter(double fire_rate)
{
    fire_rate_ = fire_rate;
    fire_timer_ = create_timer("shooter_fire_timer" + GenerateUuid());
    start_timer(fire_timer_);
}

Shooter::~Shooter()
{
    for (Bullet *bullet : bullets_)
        delete bullet;
}

void Shooter::UpdateBullets()
{
    for (Bullet *bullet : bullets_)
        bullet->Update();

    bullets_.erase(
        std::remove_if(bullets_.begin(), bullets_.end(),
                       [](Bullet *bullet)
                       {
                           if (!bullet->IsActive() ||
                               IsOffScreen(bullet->GetPosition(), screen_width(), screen_height()))
                           {
                               delete bullet;
                               return true;
                           }
                           return false;
                       }),
        bullets_.end());
}

void Shooter::DrawBullets()
{
    for (Bullet *bullet : bullets_)
        bullet->Draw();
}