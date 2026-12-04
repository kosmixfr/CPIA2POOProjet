#include "Jeu.h"

#include "Simulation.h"

Game::Game(Grille *grille) : CurrentGrid(grille), NextGrid(grille->getWidth(), grille->getHeight()) {}

Game::~Game() { delete CurrentGrid; }

void Game::update()
{
    if (isFinished())
        return;
    stable = !step(*CurrentGrid, NextGrid, regle);
    ++iteration;
}

bool Game::isFinished() const { return stable || iteration >= max_iter; }
