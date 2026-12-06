#pragma once

#include <vector>

class Grid;

class Cell
{
public:
    Cell(int x, int y, Grid *parent) : x(x), y(y), parentGrid(parent) {}
    virtual ~Cell() = default;

    virtual bool isAlive() = 0;
    virtual void MakeAlive() = 0;
    virtual void MakeDead() = 0;

    // Écrit dans `nextState` l'état suivant de la cellule
    void update(Cell *nextState);
    std::vector<Cell *> getNeighbors();

protected:
    int x, y;         // Position dans la grille
    Grid *parentGrid; // Grille parente
};

class AliveCell : public Cell
{
public:
    using Cell::Cell;
    bool isAlive() override;
    void MakeAlive() override;
    void MakeDead() override;
};

class DeadCell : public Cell
{
public:
    using Cell::Cell;
    bool isAlive() override;
    void MakeAlive() override;
    void MakeDead() override;
};
