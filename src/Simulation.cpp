#include "Simulation.h"

bool step(Grid &current, Grid &next)
{
    next.Copy(current);
    for (int y = 0; y < current.getHeight(); ++y)
        for (int x = 0; x < current.getWidth(); ++x)
            current.getAt(x, y)->update(next.getAt(x, y));

    bool changed = !same_state(current, next);
    current.Copy(next);
    return changed;
}

bool same_state(Grid &a, Grid &b)
{
    if (a.getWidth() != b.getWidth() || a.getHeight() != b.getHeight())
        return false;
    for (int y = 0; y < a.getHeight(); ++y)
        for (int x = 0; x < a.getWidth(); ++x)
            if (a.getAt(x, y)->isAlive() != b.getAt(x, y)->isAlive())
                return false;
    return true;
}

bool run_console(Grid &grid, FileManager &fileManager, const std::string &inputPath, int iterations)
{
    if (!fileManager.prepareOutput(inputPath))
        return false;

    Grid next(grid.getWidth(), grid.getHeight());
    for (int k = 1; k <= iterations; ++k)
    {
        bool changed = step(grid, next);
        if (!fileManager.saveIteration(grid, k))
            return false;
        if (!changed)
            break;
    }
    return true;
}
