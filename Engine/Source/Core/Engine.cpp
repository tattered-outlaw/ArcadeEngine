#include "Core/Engine.h"

#include "Utils/Log.h"
#include "Core/EngineConfig.h"

Engine::Engine() :
    window_(sf::VideoMode(sf::Vector2u(gConfig.windowSize)), gConfig.windowTitle, 
            sf::Style::Titlebar | sf::Style::Close),
        context_(window_)
{
    window_.setIcon(sf::Image("Content/Textures/Icon.png"));
    window_.setKeyRepeatEnabled(false);
    window_.setMouseCursorVisible(false);

    if (gConfig.disableSfmlLogs)
    {
        sf::err().rdbuf(nullptr);
    }

    context_.audio.SetGlobalVolume(gConfig.globalVolume);

    LOG_INFO("Window created");
}

bool Engine::IsRunning() const
{
    return window_.isOpen();
}

void Engine::ProcessEvents()
{
    if (const auto nextScene = context_.scenes.FetchNextScene())
    {
        EventSceneChange(*nextScene);
    }

    while (const auto event = window_.pollEvent())
    {
        event->visit(EngineVisitor{*this});
        context_.gui.ProcessEvent(*event);
    }
}

void Engine::Update()
{
    context_.time.Update();
    context_.cursor.Update(context_.time.GetDeltaTime());
}

void Engine::Render() 
{
    window_.clear();

    context_.renderer.BeginDrawing();
    window_.draw(sf::Sprite(context_.renderer.FinishDrawing()));

    context_.gui.Render();
    context_.cursor.Render();

    window_.display();
}

void Engine::EventWindowClose()
{
    window_.close();
    LOG_INFO("Window closed");
}

void Engine::EventWindowResized(sf::Vector2u size)
{
    LOG_INFO("Window resized to: {}x{}", size.x, size.y);
}

void Engine::EventFocusLost()
{
    LOG_INFO("Focus lost");
}

void Engine::EventFocusGained()
{
    LOG_INFO("Focus gained");
}

void Engine::EventGamepadConnected(int id)
{
    LOG_INFO("Gamepad {} connected", id);
}

void Engine::EventGamepadDisconnected(int id)
{
    LOG_INFO("Gamepad {} disconnected", id);
}

void Engine::EventWindowScreenshot() const
{
    context_.screenshot.Take();
}

void Engine::EventSceneChange(const std::string& name)
{
    // TODO: Implement scene switching logic
}

void Engine::EventSceneRestart()
{
    context_.scenes.RestartCurrentScene();
}

void Engine::EventSceneMenuReturn()
{
    context_.scenes.ChangeScene("Menu");
}
