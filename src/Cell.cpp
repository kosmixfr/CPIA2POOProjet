#include "Cell.h"
#include "Grid.h"

void Cell::update(Cell *nextState)
{
    int aliveNeighbors = 0;
    for (Cell *c : getNeighbors())
        if (c->isAlive())
            ++aliveNeighbors;

    // MakeAlive / MakeDead peuvent remplacer nextState : ne plus l'utiliser après
    // Règle de Conway : 3 voisines donnent la vie, 2 voisines la conservent
    if (aliveNeighbors == 3 || (isAlive() && aliveNeighbors == 2))
        nextState->MakeAlive();
    else
        nextState->MakeDead();
}

std::vector<Cell *> Cell::getNeighbors()
{
    std::vector<Cell *> neighbors;
    for (int dx = -1; dx <= 1; ++dx)
    {
        for (int dy = -1; dy <= 1; ++dy)
        {
            if (dx == 0 && dy == 0)
                continue; // la cellule elle-même
            Cell *neighbor = parentGrid->getAt(x + dx, y + dy);
            if (neighbor)
                neighbors.push_back(neighbor);
        }
    }
    return neighbors;
}

bool AliveCell::isAlive() { return true; }
void AliveCell::MakeAlive() {} // déjà vivante
void AliveCell::MakeDead() { parentGrid->setAlive(x, y, false); }

bool DeadCell::isAlive() { return false; }
void DeadCell::MakeAlive() { parentGrid->setAlive(x, y, true); }
void DeadCell::MakeDead() {} // déjà morte
