#pragma once
#include "Entity.hpp"
#include "utils.hpp"

class AutoMovingEntity : public Entity
{
protected:
    vector_2d velocity_;
    drawing_options draw_opts_;

public:
    AutoMovingEntity(const point_2d &position, double rotation, double speed, double radius)
        : Entity(position, radius)
    {
        velocity_ = vector_from_angle(rotation, speed);
    }

    virtual ~AutoMovingEntity() = default;

    virtual void Update() override
    {
        position_.x += velocity_.x;
        position_.y += velocity_.y;
    }

    virtual bool IsPlayer() override
    {
        return false;
    }
};
