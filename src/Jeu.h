#pragma once

#include "Grille.h"
#include "Regle.h"

// Nombre maximal d'itérations (générations) en mode graphique
const int max_iter = 1000;

// Logique du jeu, sans affichage
class Game
{
public:
    // Prend possession de la grille (libérée par le destructeur)
    explicit Game(Grille *grille);
    ~Game();
    Game(const Game &) = delete;
    Game &operator=(const Game &) = delete;

    void update(); // une itération, sans effet si le jeu est terminé
    bool isFinished() const;
    int getIteration() const { return iteration; }
    Grille &getGrid() { return *CurrentGrid; }

private:
    Grille *CurrentGrid;
    Grille NextGrid;
    RegleConway regle;
    int iteration = 0;
    bool stable = false;
};
