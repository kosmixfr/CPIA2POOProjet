#include "GridDrawable.h"

void GridDrawable::draw(sf::RenderTarget &target, float x, float y, float size)
{
    float side = size > 3.f ? size - 1.f : size;
    sf::RectangleShape rect({side, side});
    for (int i = 0; i < grid.getHeight(); ++i)
    {
        for (int j = 0; j < grid.getWidth(); ++j)
        {
            rect.setPosition({x + j * size, y + i * size});
            rect.setFillColor(grid.getAt(j, i)->isAlive() ? sf::Color::White : sf::Color(30, 30, 30));
            target.draw(rect);
        }
    }
}
