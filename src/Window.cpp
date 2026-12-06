#include "Window.h"

#include <algorithm>

Window::Window(Game &game, int delay) : game(game), delay(0), display(game.getGrid())
{
    setDelay(delay);
}

void Window::setDelay(int newDelay)
{
    delay = std::clamp(newDelay, 20, 5000);
}

void Window::handleEvents()
{
    while (const std::optional event = display.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            display.close();
        else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
                display.close();
            else if (key->code == sf::Keyboard::Key::Up)
                setDelay(delay / 2);
            else if (key->code == sf::Keyboard::Key::Down)
                setDelay(delay * 2);
        }
    }
}

void Window::shouldUpdate()
{
    if (clock.getElapsedTime().asMilliseconds() >= delay)
    {
        clock.restart();
        game.update();
    }
}

void Window::run()
{
    while (display.isOpen())
    {
        handleEvents();
        shouldUpdate();
        display.render(game.getIteration(), delay, game.isFinished());
    }
}
