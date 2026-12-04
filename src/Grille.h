#pragma once

#include <vector>
#include "Cellule.h"

class Grille
{
public:
    Grille(int w, int h);
    ~Grille();
    Grille(const Grille &) = delete;
    Grille &operator=(const Grille &) = delete;

    // nullptr si (x, y) est hors de la grille
    Cellule *getAt(int x, int y);
    // Remplace la cellule en (x, y) par une vivante/morte (si l'état change)
    void setAlive(int x, int y, bool alive);
    // Recopie l'état d'une grille de même taille
    void Copy(Grille &other);

    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    int width;
    int height;
    std::vector<std::vector<Cellule *>> Grid;
};
