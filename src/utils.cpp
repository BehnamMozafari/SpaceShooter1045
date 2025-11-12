#include "utils.hpp"

#define UUID_SYSTEM_GENERATOR
#include "uuid.h"

bool IsOffScreen(const point_2d &position, double screen_width, double screen_height)
{
    return position.x < -100 || position.x > screen_width + 100 ||
           position.y < -100 || position.y > screen_height + 100;
}

std::string GenerateUuid()
{
    return uuids::to_string(uuids::uuid_system_generator{}());
}

void LoadAllSounds()
{
    if (!sound_effect_named(kPlayerShootSound))
        load_sound_effect(kPlayerShootSound, "shoot_player.wav");

    if (!sound_effect_named(kEnemyShootSound))
        load_sound_effect(kEnemyShootSound, "shoot_enemy.wav");

    if (!sound_effect_named(kExplosionSound))
        load_sound_effect(kExplosionSound, "explosion.wav");

    if (!sound_effect_named(kGameOverSound))
        load_sound_effect(kGameOverSound, "game_over.wav");

    if (!music_named(kBackgroundMusic))
        load_music(kBackgroundMusic, "bg_music.mp3");

    if (!sound_effect_named(kPowerUpSound))
        load_sound_effect(kPowerUpSound, "powerup.wav");
}

font LoadBodyFont()
{
    if (!font_named("body_font"))
    {
        return load_font("body_font", "pixel4x4.ttf");
    }
    return font_named("body_font");
}