#pragma once
#include "splashkit.h"

class Entity
{
protected:
    point_2d position_;
    double rotation_;
    double radius_;
    bitmap sprite_;
    bool active_ = true;

public:
    Entity(const point_2d &position, double radius)
    {
        position_ = position;
        radius_ = radius;
        active_ = true;
    }
    virtual ~Entity() = default;

    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual void OnCollide(Entity *other) = 0;
    virtual bool IsPlayer() = 0;

    bool IsActive() { return active_; }
    void Deactivate() { active_ = false; }
    bool Collided(Entity *other) { return circles_intersect({position_, radius_}, {other->GetPosition(), other->GetRadius()}); }

    point_2d GetPosition() { return position_; }
    double GetRadius() { return radius_; }
};