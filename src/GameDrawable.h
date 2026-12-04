#pragma once

#include <SFML/Graphics.hpp>

class GameDrawable
{
public:
    virtual ~GameDrawable() = default;
    // Dessine l'objet dans `target`, en (x, y), sur une zone de `size` pixels
    virtual void draw(sf::RenderTarget &target, float x, float y, float size) = 0;
};
