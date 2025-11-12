#pragma once
#include "Entity.hpp"
#include "Shooter.hpp"
#include <vector>
#include "Bullet.hpp"
#include "PowerUp.hpp"

const int kPlayerFireRate = 300;
const double kPlayerBitmapRadius = 25.0;
const double kPlayerSpeed = 5.0;
const double kPlayerStartLives = 3;
const double kPlayerRotationSpeed = 5.0;
const double kPlayerShotSpreadAngle = 15.0;

class Player : public Entity, public Shooter
{
private:
    int lives_;
    double speed_;
    bitmap shielded_sprite_;
    bool shield_active_ = false;
    bool multi_shot_active_ = false;
    std::vector<ActivePowerUp> active_power_ups_;

    void HandleInput();
    void Fire() override;
    void RemoveExpiredPowerUps();
    bool IsPowerUpActive(PowerUpType type);

public:
    Player(const point_2d &start_pos);

    void Update() override;
    void Draw() override;
    void OnCollide(Entity *other) override;
    bool IsPlayer() override;

    void ResetPosition();
    void Reset();
    void AddPowerUp(PowerUpType type, int duration_ms, bitmap icon);

    std::vector<ActivePowerUp> &GetActivePowerUps() { return active_power_ups_; }
    int GetLives() const { return lives_; }
    void AddLife() { lives_++; }
};
