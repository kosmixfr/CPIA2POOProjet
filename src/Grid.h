#pragma once

#include <vector>
#include "Cell.h"

class Grid
{
public:
    Grid(int w, int h);
    ~Grid();
    Grid(const Grid &) = delete;
    Grid &operator=(const Grid &) = delete;

    // nullptr si (x, y) est hors de la grille
    Cell *getAt(int x, int y);
    // Remplace la cellule en (x, y) par une vivante/morte (si l'état change)
    void setAlive(int x, int y, bool alive);
    // Recopie l'état d'une grille de même taille
    void Copy(Grid &other);

    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    int width;
    int height;
    std::vector<std::vector<Cell *>> cells;
};
