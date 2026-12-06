#include "Display.h"

#include <algorithm>
#include <string>

Display::Display(Grid &grid) : drawable(grid)
{
    int cols = grid.getWidth();
    int rows = grid.getHeight();
    // 20 pixels par cellule, moins si la grille ne tient pas à l'écran
    cell = std::min({20.f, 1200.f / cols, 800.f / rows});

    window.create(sf::VideoMode({std::max(1u, static_cast<unsigned>(cols * cell)),
                                 std::max(1u, static_cast<unsigned>(rows * cell))}),
                  "Cocasse");
    window.setFramerateLimit(60);
}

bool Display::isOpen() const { return window.isOpen(); }

void Display::close() { window.close(); }

std::optional<sf::Event> Display::pollEvent() { return window.pollEvent(); }

void Display::render(int iteration, int delay, bool finished)
{
    std::string title = "Cocasse - iteration " + std::to_string(iteration) +
                        " - " + std::to_string(delay) + " ms";
    if (finished)
        title += " - finished";
    window.setTitle(title);

    window.clear(sf::Color::Black);
    drawable.draw(window, 0.f, 0.f, cell);
    window.display();
}
