#include "FileManager.h"

#include <fstream>

const int TAILLE_MAX = 1000; // nombre maximal de lignes ou de colonnes

Grille *FileManager::load(std::istream &in) const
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

Grille *FileManager::load(const std::string &path) const
{
    std::ifstream file(path);
    if (!file)
        return nullptr;
    return load(file);
}

void FileManager::save(Grille &grille, std::ostream &out) const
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

bool FileManager::prepareOutput(const std::string &inputPath)
{
    outputDir = inputPath + "_out";
    std::error_code erreur;
    std::filesystem::create_directories(outputDir, erreur);
    if (erreur)
        return false;

    // Supprime les résultats d'une exécution précédente
    for (int k = 1; std::filesystem::remove(iterationPath(k), erreur); ++k)
    {
    }
    return true;
}

bool FileManager::saveIteration(Grille &grille, int k) const
{
    std::ofstream out(iterationPath(k));
    save(grille, out);
    out.flush();
    return static_cast<bool>(out);
}

std::filesystem::path FileManager::iterationPath(int k) const
{
    return outputDir / ("iter_" + std::to_string(k) + ".txt");
}
