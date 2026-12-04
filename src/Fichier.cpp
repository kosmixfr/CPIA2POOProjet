#include "Fichier.h"

#include <fstream>

const int TAILLE_MAX = 1000; // nombre maximal de lignes ou de colonnes

Grille *load_grille_stream(std::istream &in)
{
    int lignes = 0, colonnes = 0;
    if (!(in >> lignes >> colonnes))
        return nullptr;
    if (lignes <= 0 || colonnes <= 0 || lignes > TAILLE_MAX || colonnes > TAILLE_MAX)
        return nullptr;

    Grille *grille = new Grille(colonnes, lignes);
    for (int y = 0; y < lignes; ++y)
    {
        for (int x = 0; x < colonnes; ++x)
        {
            std::string valeur;
            if (!(in >> valeur) || (valeur != "0" && valeur != "1"))
            {
                delete grille;
                return nullptr;
            }
            grille->setAlive(x, y, valeur == "1");
        }
    }

    std::string reste;
    if (in >> reste) // valeurs en trop
    {
        delete grille;
        return nullptr;
    }
    return grille;
}

Grille *load_grille(const std::string &path)
{
    std::ifstream file(path);
    if (!file)
        return nullptr;
    return load_grille_stream(file);
}

void save_grille(Grille &grille, std::ostream &out)
{
    out << grille.getHeight() << ' ' << grille.getWidth() << '\n';
    for (int y = 0; y < grille.getHeight(); ++y)
    {
        for (int x = 0; x < grille.getWidth(); ++x)
        {
            if (x > 0)
                out << ' ';
            out << (grille.getAt(x, y)->isAlive() ? 1 : 0);
        }
        out << '\n';
    }
}
