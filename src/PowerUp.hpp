#pragma once
#include "Entity.hpp"

class Player;

enum class PowerUpType
{
    kShield,
    kMultishot,
};

struct ActivePowerUp
{
    PowerUpType type;
    timer powerup_timer;
    int duration_ms;
    bitmap icon;
};

class PowerUp : public Entity
{
private:
    timer active_timer_;
    int active_duration_;

public:
    PowerUp(const point_2d &pos, double radius, int active_duration);

    virtual ~PowerUp() = default;

    virtual void ApplyTo(Player &player) = 0;

    void Update() override;
    void Draw() override;
    void OnCollide(Entity *other) override;
    bool IsPlayer() override { return false; }
};
