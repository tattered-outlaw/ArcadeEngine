#include "Core/Engine.h"

#include "Core/EngineConfig.h"

Engine::Engine() :
    window_(sf::VideoMode(sf::Vector2u(gConfig.windowSize)), gConfig.windowTitle, sf::Style::Titlebar | sf::Style::Close)
{
    window_.setIcon(sf::Image("Content/Textures/Icon.png"));
}

bool Engine::IsRunning() const
{
    return window_.isOpen();
}

void Engine::ProcessEvents()
{
    window_.handleEvents(EngineVisitor{*this});
}

void Engine::Update()
{
}

void Engine::Render() 
{
    window_.clear();

    window_.display();
}

void Engine::EventWindowClose()
{
    window_.close();
}