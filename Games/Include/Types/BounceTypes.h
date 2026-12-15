#pragma once

#include "Config/BounceConfig.h"

namespace Bounce
{
    enum Action { MoveLeft, MoveRight };

    struct Paddle
    {
        sf::RectangleShape shape;
        sf::ConvexShape body;
        sf::ConvexShape highlight;
        float speed;
    };

    struct Ball
    {
        sf::CircleShape shape;
        sf::CircleShape glow;
        sf::CircleShape highlight;
        sf::Vector2f direction;
        float speed;
    };

    struct Stats
    {
        int score;
        int highScore;
        int lives;

        sf::Text scoreText{GetDefaultFont()};
        sf::Text highScoreText{GetDefaultFont()};
        sf::CircleShape lifeIndicator{LIFE_INDICATOR_RADIUS, 32};
    };
}
