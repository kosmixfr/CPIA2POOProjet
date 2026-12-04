#include "Cellule.h"
#include "Grille.h"

void Cellule::update(Cellule *nextState)
{
    int aliveNeighbors = 0;
    for (Cellule *c : getNeighbors())
        if (c->isAlive())
            ++aliveNeighbors;

    // MakeAlive / MakeDead peuvent remplacer nextState : ne plus l'utiliser après
    // Règle de Conway : 3 voisines donnent la vie, 2 voisines la conservent
    if (aliveNeighbors == 3 || (isAlive() && aliveNeighbors == 2))
        nextState->MakeAlive();
    else
        nextState->MakeDead();
}

std::vector<Cellule *> Cellule::getNeighbors()
{
    std::vector<Cellule *> neighbors;
    for (int dx = -1; dx <= 1; ++dx)
    {
        for (int dy = -1; dy <= 1; ++dy)
        {
            if (dx == 0 && dy == 0)
                continue; // la cellule elle-même
            Cellule *neighbor = parentGrid->getAt(x + dx, y + dy);
            if (neighbor)
                neighbors.push_back(neighbor);
        }
    }
    return neighbors;
}

bool CelluleVivante::isAlive() { return true; }
void CelluleVivante::MakeAlive() {} // déjà vivante
void CelluleVivante::MakeDead() { parentGrid->setAlive(x, y, false); }

bool CelluleMorte::isAlive() { return false; }
void CelluleMorte::MakeAlive() { parentGrid->setAlive(x, y, true); }
void CelluleMorte::MakeDead() {} // déjà morte
