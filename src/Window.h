#pragma once

#include <SFML/System/Clock.hpp>
#include "Display.h"
#include "Game.h"

// Boucle du mode graphique. Haut / Bas : accélérer / ralentir, Échap : quitter.
class Window
{
public:
    // delay : durée entre deux itérations, en millisecondes
    Window(Game &game, int delay);
    void run();

private:
    void handleEvents();
    void shouldUpdate();
    void setDelay(int newDelay);

    Game &game;
    int delay;
    sf::Clock clock;
    Display display;
};
