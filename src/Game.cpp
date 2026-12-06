#include "Game.h"

#include "Simulation.h"

Game::Game(Grid *grid) : CurrentGrid(grid), NextGrid(grid->getWidth(), grid->getHeight()) {}

Game::~Game() { delete CurrentGrid; }

void Game::update()
{
    if (isFinished())
        return;
    stable = !step(*CurrentGrid, NextGrid);
    ++iteration;
}

bool Game::isFinished() const { return stable || iteration >= max_iter; }
