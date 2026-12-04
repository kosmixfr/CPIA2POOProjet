#pragma once

#include <vector>
#include "Regle.h"

class Grille;

class Cellule
{
public:
    Cellule(int x, int y, Grille *parent) : x(x), y(y), parentGrid(parent) {}
    virtual ~Cellule() = default;

    virtual bool isAlive() = 0;
    virtual void MakeAlive() = 0;
    virtual void MakeDead() = 0;

    // Écrit dans `nextState` l'état suivant de la cellule
    void update(Cellule *nextState, const Regle &regle);
    std::vector<Cellule *> getNeighbors();

protected:
    int x, y;           // Position dans la grille
    Grille *parentGrid; // Grille parente
};

class CelluleVivante : public Cellule
{
public:
    using Cellule::Cellule;
    bool isAlive() override;
    void MakeAlive() override;
    void MakeDead() override;
};

class CelluleMorte : public Cellule
{
public:
    using Cellule::Cellule;
    bool isAlive() override;
    void MakeAlive() override;
    void MakeDead() override;
};
