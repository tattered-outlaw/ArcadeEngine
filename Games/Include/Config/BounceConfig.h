#pragma once

#include "Scene/Scene.h"

namespace Bounce
{
    const sf::Vector2f SHADOW_OFFSET(0.f, 3.f);
    const sf::Color SHADOW_COLOR(12, 8, 24, 70);

    const int PADDLE_LIVES = 10;
    const sf::Vector2f PADDLE_SIZE(120, 20);
    const float PADDLE_CORNER_RADIUS = 7.f;
    const sf::Color PADDLE_HIGHLIGHT_COLOR(220, 199, 253, 175);
    const float PADDLE_SPEED = 750;
    const sf::Color PADDLE_COLOR(171, 137, 230);

    const float BALL_RADIUS = 10;
    const unsigned int BALL_POINT_COUNT = 64;
    const float BALL_SPEED = 250;
    const sf::Color BALL_COLOR(250, 168, 63);
    const sf::Color BALL_GLOW_COLOR(255, 180, 65, 28);
    const sf::Color BALL_HIGHLIGHT_COLOR(255, 231, 180);
    const float BALL_SPAWN_COOLDOWN_DURATION = 2;

    const unsigned int IMPACT_PARTICLE_COUNT = 8;
    const float IMPACT_PARTICLE_SPEED = 110.f;
    const float IMPACT_PARTICLE_LIFETIME = 0.3f;
    const float IMPACT_PARTICLE_RADIUS = 2.5f;
    const sf::Color IMPACT_PARTICLE_COLOR(255, 205, 110, 210);
    const sf::Color STATS_SCORE_TEXT_COLOR(190, 165, 225);
    const std::string_view STATS_HIGH_SCORE_KEY = "Bounce:High Score";
    const sf::Color STATS_HIGH_SCORE_TEXT_COLOR(150, 120, 190);
    const sf::Color LIVES_INDICATOR_COLOR(245, 145, 40);
    const sf::Color LOST_LIFE_INDICATOR_COLOR(100, 80, 125);
    const float LIFE_INDICATOR_RADIUS = 6.f;
    const float LIFE_INDICATOR_GAP = 7.f;

    const unsigned int STATS_SCORE_TEXT_SIZE = 24;
    const unsigned int STATS_SECONDARY_TEXT_SIZE = 18;

    const std::string BACKGROUND_TEXTURE_FILENAME = "PurpleBackground.png";

    const std::string BOUNCE_SOUND_FILENAME = "Bonus.mp3";
    const float BOUNCE_SOUND_VOLUME = 10;

    const std::string MUSIC_FILENAME = "Music.mp3";
    const float MUSIC_VOLUME = 5;
    const float MUSIC_PITCH = 1;
}
