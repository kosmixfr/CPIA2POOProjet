#pragma once

#include <SFML/System/Clock.hpp>
#include "Affichage.h"
#include "Jeu.h"

// Boucle du mode graphique. Haut / Bas : accélérer / ralentir, Échap : quitter.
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
    int delai;
    sf::Clock horloge;
    Affichage affichage;
};
