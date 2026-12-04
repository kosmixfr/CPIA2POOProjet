#include "Simulation.h"

#include <filesystem>
#include <fstream>
#include "Fichier.h"

bool step(Grille &current, Grille &next, const Regle &regle)
{
    next.Copy(current);
    for (int y = 0; y < current.getHeight(); ++y)
        for (int x = 0; x < current.getWidth(); ++x)
            current.getAt(x, y)->update(next.getAt(x, y), regle);

    bool changed = !same_state(current, next);
    current.Copy(next);
    return changed;
}

bool same_state(Grille &a, Grille &b)
{
    if (a.getWidth() != b.getWidth() || a.getHeight() != b.getHeight())
        return false;
    for (int y = 0; y < a.getHeight(); ++y)
        for (int x = 0; x < a.getWidth(); ++x)
            if (a.getAt(x, y)->isAlive() != b.getAt(x, y)->isAlive())
                return false;
    return true;
}

bool run_console(Grille &grille, const std::string &inputPath, int iterations)
{
    const std::filesystem::path dir = inputPath + "_out";
    std::error_code erreur;
    std::filesystem::create_directories(dir, erreur);
    if (erreur)
        return false;

    // Supprime les résultats d'une exécution précédente
    for (int k = 1; std::filesystem::remove(dir / ("iter_" + std::to_string(k) + ".txt"), erreur); ++k)
    {
    }

    Grille next(grille.getWidth(), grille.getHeight());
    RegleConway regle;
    for (int k = 1; k <= iterations; ++k)
    {
        bool changed = step(grille, next, regle);
        std::ofstream out(dir / ("iter_" + std::to_string(k) + ".txt"));
        save_grille(grille, out);
        if (!out)
            return false;
        if (!changed)
            break;
    }
    return true;
}
