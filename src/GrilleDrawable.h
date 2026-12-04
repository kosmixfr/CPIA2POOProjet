#pragma once

#include "GameDrawable.h"
#include "Grille.h"

// Partie visuelle d'une grille, séparée de la logique
class GrilleDrawable : public GameDrawable
{
public:
    explicit GrilleDrawable(Grille &grille) : grille(grille) {}
    // x, y : coin haut-gauche de la grille ; size : taille d'une cellule en pixels
    void draw(sf::RenderTarget &target, float x, float y, float size) override;

private:
    Grille &grille;
};
