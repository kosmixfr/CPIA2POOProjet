#include "Grid.h"

Grid::Grid(int w, int h) : width(w), height(h)
{
    cells.resize(height, std::vector<Cell *>(width, nullptr));
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            cells[i][j] = new DeadCell(j, i, this); // toutes mortes au départ
}

Grid::~Grid()
{
    for (auto &row : cells)
        for (Cell *c : row)
            delete c;
}

Cell *Grid::getAt(int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return nullptr;
    return cells[y][x];
}

void Grid::setAlive(int x, int y, bool alive)
{
    Cell *old = getAt(x, y);
    if (!old || old->isAlive() == alive)
        return;
    if (alive)
        cells[y][x] = new AliveCell(x, y, this);
    else
        cells[y][x] = new DeadCell(x, y, this);
    delete old;
}

void Grid::Copy(Grid &other)
{
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            setAlive(j, i, other.getAt(j, i)->isAlive());
}
