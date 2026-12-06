#include "FileManager.h"

#include <fstream>

const int MAX_SIZE = 1000; // nombre maximal de lignes ou de colonnes

Grid *FileManager::load(std::istream &in) const
{
    int rows = 0, cols = 0;
    if (!(in >> rows >> cols))
        return nullptr;
    if (rows <= 0 || cols <= 0 || rows > MAX_SIZE || cols > MAX_SIZE)
        return nullptr;

    Grid *grid = new Grid(cols, rows);
    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            std::string value;
            if (!(in >> value) || (value != "0" && value != "1"))
            {
                delete grid;
                return nullptr;
            }
            grid->setAlive(x, y, value == "1");
        }
    }

    std::string extra;
    if (in >> extra) // valeurs en trop
    {
        delete grid;
        return nullptr;
    }
    return grid;
}

Grid *FileManager::load(const std::string &path) const
{
    std::ifstream file(path);
    if (!file)
        return nullptr;
    return load(file);
}

void FileManager::save(Grid &grid, std::ostream &out) const
{
    out << grid.getHeight() << ' ' << grid.getWidth() << '\n';
    for (int y = 0; y < grid.getHeight(); ++y)
    {
        for (int x = 0; x < grid.getWidth(); ++x)
        {
            if (x > 0)
                out << ' ';
            out << (grid.getAt(x, y)->isAlive() ? 1 : 0);
        }
        out << '\n';
    }
}

bool FileManager::prepareOutput(const std::string &inputPath)
{
    outputDir = inputPath + "_out";
    std::error_code err;
    std::filesystem::create_directories(outputDir, err);
    if (err)
        return false;

    // Supprime les résultats d'une exécution précédente
    for (int k = 1; std::filesystem::remove(iterationPath(k), err); ++k)
    {
    }
    return true;
}

bool FileManager::saveIteration(Grid &grid, int k) const
{
    std::ofstream out(iterationPath(k));
    save(grid, out);
    out.flush();
    return static_cast<bool>(out);
}

std::filesystem::path FileManager::iterationPath(int k) const
{
    return outputDir / ("iter_" + std::to_string(k) + ".txt");
}
