#include "BounceImpactParticles.h"
#include "Config/BounceConfig.h"

#include <cmath>
#include <numbers>

using namespace Bounce;

void ImpactParticles::Emit(sf::Vector2f position)
{
    for (unsigned int i = 0; i < IMPACT_PARTICLE_COUNT; ++i)
    {
        const float fraction = (static_cast<float>(i) + 0.5f) / IMPACT_PARTICLE_COUNT;
        const float angle = (-0.9f + fraction * 0.8f) * std::numbers::pi_v<float>;
        const float speed = IMPACT_PARTICLE_SPEED * (0.65f + 0.35f * (i % 3) / 2.f);
        particles_.push_back({position,
            sf::Vector2f(std::cos(angle), std::sin(angle)) * speed,
            IMPACT_PARTICLE_LIFETIME});
    }
}

void ImpactParticles::Update(float deltaTime)
{
    for (auto& particle : particles_)
    {
        particle.position += particle.velocity * deltaTime;
        particle.remaining -= deltaTime;
    }
    std::erase_if(particles_, [](const Particle& particle) { return particle.remaining <= 0.f; });
}

void ImpactParticles::Draw(RenderManager& renderer) const
{
    sf::CircleShape dot(IMPACT_PARTICLE_RADIUS, 16);
    dot.setOrigin(dot.getGeometricCenter());
    for (const auto& particle : particles_)
    {
        const float fade = particle.remaining / IMPACT_PARTICLE_LIFETIME;
        auto color = IMPACT_PARTICLE_COLOR;
        color.a = static_cast<std::uint8_t>(color.a * fade);
        dot.setFillColor(color);
        dot.setScale({fade, fade});
        dot.setPosition(particle.position);
        renderer.Draw(dot);
    }
}

void ImpactParticles::Clear()
{
    particles_.clear();
}