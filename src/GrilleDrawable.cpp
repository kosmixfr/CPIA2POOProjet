#include "GrilleDrawable.h"

void GrilleDrawable::draw(sf::RenderTarget &target, float x, float y, float size)
{
    float cote = size > 3.f ? size - 1.f : size;
    sf::RectangleShape rect({cote, cote});
    for (int i = 0; i < grille.getHeight(); ++i)
    {
        for (int j = 0; j < grille.getWidth(); ++j)
        {
            rect.setPosition({x + j * size, y + i * size});
            rect.setFillColor(grille.getAt(j, i)->isAlive() ? sf::Color::White : sf::Color(30, 30, 30));
            target.draw(rect);
        }
    }
}
