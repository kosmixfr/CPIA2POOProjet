#pragma once

#include "GameDrawable.h"
#include "Grid.h"

// Partie visuelle d'une grille, séparée de la logique
class GridDrawable : public GameDrawable
{
public:
    explicit GridDrawable(Grid &grid) : grid(grid) {}
    // x, y : coin haut-gauche de la grille ; size : taille d'une cellule en pixels
    void draw(sf::RenderTarget &target, float x, float y, float size) override;

private:
    Grid &grid;
};
