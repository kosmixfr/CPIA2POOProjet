#pragma once

#include <optional>
#include <SFML/Graphics.hpp>
#include "Grid.h"
#include "GridDrawable.h"

// Seule classe qui manipule la fenêtre SFML : ouverture, titre et dessin
class Display
{
public:
    // Ouvre une fenêtre adaptée à la taille de la grille
    explicit Display(Grid &grid);

    bool isOpen() const;
    void close();
    std::optional<sf::Event> pollEvent();
    // Met à jour le titre et redessine la grille
    void render(int iteration, int delay, bool finished);

private:
    GridDrawable drawable;
    float cell; // taille d'une cellule en pixels
    sf::RenderWindow window;
};
