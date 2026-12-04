#include "Grille.h"

Grille::Grille(int w, int h) : width(w), height(h)
{
    Grid.resize(height, std::vector<Cellule *>(width, nullptr));
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            Grid[i][j] = new CelluleMorte(j, i, this); // toutes mortes au départ
}

Grille::~Grille()
{
    for (auto &row : Grid)
        for (Cellule *c : row)
            delete c;
}

Cellule *Grille::getAt(int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return nullptr;
    return Grid[y][x];
}

void Grille::setAlive(int x, int y, bool alive)
{
    Cellule *old = getAt(x, y);
    if (!old || old->isAlive() == alive)
        return;
    if (alive)
        Grid[y][x] = new CelluleVivante(x, y, this);
    else
        Grid[y][x] = new CelluleMorte(x, y, this);
    delete old;
}

void Grille::Copy(Grille &other)
{
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            setAlive(j, i, other.getAt(j, i)->isAlive());
}
