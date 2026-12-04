#pragma once

#include <SFML/Graphics.hpp>
#include "GrilleDrawable.h"
#include "Jeu.h"

// Interface graphique. Haut / Bas : accélérer / ralentir, Échap : quitter.
class Fenetre
{
public:
    // delai : durée entre deux itérations, en millisecondes
    Fenetre(Game &game, int delai);
    void run();

private:
    void handleEvents();
    void shouldUpdate();
    void changerDelai(int nouveau);

    Game &game;
    GrilleDrawable dessin;
    float cell; // taille d'une cellule en pixels
    int delai;
    sf::Clock horloge;
    sf::RenderWindow window;
};
