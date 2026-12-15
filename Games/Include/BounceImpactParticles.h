#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Managers/RenderManager.h"

namespace Bounce
{
class ImpactParticles
{
private:
    struct Particle
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remaining;
    };

    std::vector<Particle> particles_;

public:
    void Emit(sf::Vector2f position);
    void Update(float deltaTime);
    void Draw(RenderManager& renderer) const;
    void Clear();
};
}
