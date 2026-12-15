#include "Bounce.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace
{
    sf::ConvexShape RoundedRectangle(sf::Vector2f size, float radius)
    {
        radius = std::clamp(radius, 0.f, std::min(size.x, size.y) * 0.5f);
        const sf::Vector2f centres[] = {
            {size.x - radius, radius},
            {size.x - radius, size.y - radius},
            {radius, size.y - radius},
            {radius, radius}
        };

        constexpr unsigned int segments = 12;
        sf::ConvexShape rectangle(4 * (segments + 1));
        for (unsigned int corner = 0; corner < 4; ++corner)
        {
            for (unsigned int point = 0; point <= segments; ++point)
            {
                const float angle = (static_cast<float>(corner) - 1.f
                    + static_cast<float>(point) / segments) * std::numbers::pi_v<float> * 0.5f;
                rectangle.setPoint(corner * (segments + 1) + point,
                    centres[corner] + sf::Vector2f(std::cos(angle), std::sin(angle)) * radius);
            }
        }
        return rectangle;
    }
}


using namespace Bounce;

Game::Game(EngineContext& context) :
    Scene(context),
    ballSpawnCooldown(BALL_SPAWN_COOLDOWN_DURATION),
    bounceSound(*ctx.resources.FetchSound(BOUNCE_SOUND_FILENAME)),
    music(*ctx.resources.FetchMusic(MUSIC_FILENAME))
{
    InitPaddle();
    InitStats();
    InitBackground();
    InitBounceSound();
    InitMusic();
}

void Game::InitPaddle()
{
    paddle.shape.setFillColor(PADDLE_COLOR);
    paddle.shape.setSize(PADDLE_SIZE);
    paddle.shape.setOrigin(paddle.shape.getGeometricCenter());

    paddle.body = RoundedRectangle(PADDLE_SIZE, PADDLE_CORNER_RADIUS);
    paddle.body.setFillColor(PADDLE_COLOR);
    paddle.highlight = RoundedRectangle({PADDLE_SIZE.x - 2.f * PADDLE_CORNER_RADIUS,
                                         PADDLE_SIZE.y * 0.12f}, PADDLE_SIZE.y * 0.06f);
    paddle.highlight.setFillColor(PADDLE_HIGHLIGHT_COLOR);
    paddle.speed = PADDLE_SPEED;
}

void Game::InitStats()
{
    stats.scoreText.setFillColor(STATS_SCORE_TEXT_COLOR);
    stats.scoreText.setPosition({24.f, 20.f});
    stats.scoreText.setCharacterSize(STATS_SCORE_TEXT_SIZE);

    stats.highScoreText.setFillColor(STATS_HIGH_SCORE_TEXT_COLOR);
    stats.highScoreText.setPosition({gConfig.windowSize.x * 0.5f, 24.f});
    stats.highScoreText.setCharacterSize(STATS_SECONDARY_TEXT_SIZE);

    stats.lifeIndicator.setOrigin(stats.lifeIndicator.getGeometricCenter());
}

void Game::InitBackground()
{
    background.setTexture(ctx.resources.FetchTexture(BACKGROUND_TEXTURE_FILENAME));
    background.setSize(gConfig.windowSize);
}

void Game::InitBounceSound()
{
    bounceSound.setVolume(BOUNCE_SOUND_VOLUME);
}

void Game::InitMusic()
{
    music.setVolume(MUSIC_VOLUME);
    music.setPitch(MUSIC_PITCH);
    music.setLooping(true);
}

void Game::Start()
{
    ctx.cursor.SetVisible(false);

    BindInputs();

    balls.clear();
    impactParticles_.Clear();

    StartPaddle();
    StartStats();
    StartMusic();

    ballSpawnCooldown.Restart();
}

void Game::BindInputs()
{
    ctx.input.Bind(MoveLeft, Input::Keyboard{sf::Keyboard::Scan::Left});
    ctx.input.Bind(MoveLeft, Input::Axis{sf::Joystick::Axis::X, -0.25f});

    ctx.input.Bind(MoveRight, Input::Keyboard{sf::Keyboard::Scan::Right});
    ctx.input.Bind(MoveRight, Input::Axis{sf::Joystick::Axis::X, 0.25f});
}

void Game::StartPaddle()
{
    paddle.shape.setPosition(gConfig.windowSize.componentWiseMul({0.50f, 0.90f}));
}

void Game::StartStats()
{
    stats.score = 0;
    stats.scoreText.setString("Score: 0");

    stats.highScore = ctx.save.Get<int>(STATS_HIGH_SCORE_KEY);
    stats.highScoreText.setString("High: " + std::to_string(stats.highScore));
    const auto highScoreBounds = stats.highScoreText.getLocalBounds();
    stats.highScoreText.setOrigin({highScoreBounds.position.x + highScoreBounds.size.x * 0.5f, 0.f});

    stats.lives = PADDLE_LIVES;
}

void Game::StartMusic()
{
    music.play();
}

void Game::Update()
{
    if (ballSpawnCooldown.IsOver())
    {
        EventBallSpawn();
        ballSpawnCooldown.Restart();
    }

    UpdatePaddle();
    UpdateBalls();

    impactParticles_.Update(ctx.time.GetDeltaTime());
    HandleCollisions();
}

void Game::UpdatePaddle()
{
    sf::Vector2f lastPosition = paddle.shape.getPosition();

    if (ctx.input.Pressed(MoveLeft))
    {
        paddle.shape.move({-paddle.speed * ctx.time.GetDeltaTime(), 0});
    }
    if (ctx.input.Pressed(MoveRight))
    {
        paddle.shape.move({paddle.speed * ctx.time.GetDeltaTime(), 0});
    }

    if (IsOutsideWindowLeft(paddle.shape) || IsOutsideWindowRight(paddle.shape))
    {
        paddle.shape.setPosition(lastPosition);
    }
}

void Game::UpdateBalls()
{
    for (auto& ball : balls)
    {
        UpdateBall(ball);
    }
}

void Game::UpdateBall(Ball& ball)
{
    sf::Vector2f lastPosition = ball.shape.getPosition();

    ball.shape.move(ball.direction * ball.speed * ctx.time.GetDeltaTime());

    if (IsOutsideWindowLeft(ball.shape) || IsOutsideWindowRight(ball.shape))
    {
        ball.direction.x *= -1;
        ball.shape.setPosition(lastPosition);
    }

    if (IsOutsideWindowTop(ball.shape))
    {
        ball.direction.y *= -1;
        ball.shape.setPosition(lastPosition);
    }
}

void Game::EventBallSpawn()
{
    auto& ball = balls.emplace_back();

    ball.shape.setFillColor(BALL_COLOR);
    ball.shape.setRadius(BALL_RADIUS);
    ball.shape.setPointCount(BALL_POINT_COUNT);
    ball.shape.setOrigin(ball.shape.getGeometricCenter());
    ball.shape.setPosition(gConfig.windowSize.componentWiseMul({0.50f, 0.25f}));

    ball.glow = sf::CircleShape(BALL_RADIUS * 1.4f, BALL_POINT_COUNT);
    ball.glow.setOrigin(ball.glow.getGeometricCenter());
    ball.glow.setFillColor(BALL_GLOW_COLOR);

    ball.highlight = sf::CircleShape(BALL_RADIUS * 0.25f, BALL_POINT_COUNT);
    ball.highlight.setOrigin(ball.highlight.getGeometricCenter());
    ball.highlight.setScale({1.f, 0.65f});
    ball.highlight.setFillColor(BALL_HIGHLIGHT_COLOR);
    ball.direction = {1, ctx.random.Angle(sf::Angle::Zero, sf::degrees(360))};
    ball.speed = BALL_SPEED;
}

void Game::EventBallsMissed(int ballsMissed)
{
    stats.lives -= ballsMissed;

    if (stats.lives <= 0)
    {
        ctx.save.Set(STATS_HIGH_SCORE_KEY, std::max(stats.score, stats.highScore));

        LOG_INFO("You Lose! Score: {}", stats.score);
        ctx.scenes.RestartCurrentScene();
    }
}

void Game::HandleCollisions()
{
    HandleCollisionsPaddleBalls();
    HandleCollisionsBallsMap();
}

void Game::HandleCollisionsPaddleBalls()
{
    for (auto& ball : balls)
    {
        if (ball.direction.y > 0 && Intersects(ball.shape, paddle.shape))
        {
            ResolveCollisionPaddleBall(ball);
        }
    }
}

void Game::ResolveCollisionPaddleBall(Ball& ball)
{
    ball.direction.y *= -1;
    bounceSound.play();
    impactParticles_.Emit({ball.shape.getGlobalBounds().getCenter().x, paddle.shape.getGlobalBounds().position.y});

    stats.score++;
    stats.scoreText.setString("Score: " + std::to_string(stats.score));
}

void Game::HandleCollisionsBallsMap()
{
    int ballsMissed = (int)std::erase_if(balls, [](const Ball& ball) {
        return IsOutsideWindowBottom(ball.shape);
    });

    if (ballsMissed > 0)
    {
        EventBallsMissed(ballsMissed);
    }
}

void Game::Render() const
{
    ctx.renderer.Draw(background);

    const sf::Vector2f paddleTopLeft = paddle.shape.getPosition() - paddle.shape.getOrigin();
    auto paddleBody = paddle.body;
    paddleBody.setPosition(paddleTopLeft);
    auto paddleShadow = paddleBody;
    paddleShadow.move(SHADOW_OFFSET);
    paddleShadow.setFillColor(SHADOW_COLOR);
    ctx.renderer.Draw(paddleShadow);
    ctx.renderer.Draw(paddleBody);

    auto paddleHighlight = paddle.highlight;
    paddleHighlight.setPosition(paddleTopLeft + sf::Vector2f(PADDLE_CORNER_RADIUS, PADDLE_SIZE.y * 0.12f));
    ctx.renderer.Draw(paddleHighlight);

    for (const auto& ball : balls)
    {
        auto shadow = ball.shape;
        shadow.move(SHADOW_OFFSET);
        shadow.setFillColor(SHADOW_COLOR);
        ctx.renderer.Draw(shadow);
        auto glow = ball.glow;
        glow.setPosition(ball.shape.getPosition());
        ctx.renderer.Draw(glow);
        ctx.renderer.Draw(ball.shape);

        auto highlight = ball.highlight;
        highlight.setPosition(ball.shape.getPosition() + sf::Vector2f(-BALL_RADIUS * 0.3f, -BALL_RADIUS * 0.35f));
        ctx.renderer.Draw(highlight);
    }

    impactParticles_.Draw(ctx.renderer);

    ctx.renderer.Draw(stats.scoreText);
    ctx.renderer.Draw(stats.highScoreText);
    auto indicator = stats.lifeIndicator;
    const float spacing = 2.f * LIFE_INDICATOR_RADIUS + LIFE_INDICATOR_GAP;
    for (int i = 0; i < PADDLE_LIVES; ++i)
    {
        indicator.setFillColor(i < stats.lives ? LIVES_INDICATOR_COLOR : LOST_LIFE_INDICATOR_COLOR);
        indicator.setPosition({gConfig.windowSize.x - 24.f - LIFE_INDICATOR_RADIUS
                                  - (PADDLE_LIVES - 1 - i) * spacing,
                               38.f});
        ctx.renderer.Draw(indicator);
    }
}

void Game::OnPause(bool paused)
{
    if (paused)
    {
        ballSpawnCooldown.Stop();
        music.pause();
        bounceSound.stop();
    }
    else
    {
        ballSpawnCooldown.Start();
        music.play();
    }
}

void Game::OnCleanup()
{
    music.stop();
    bounceSound.stop();
}
