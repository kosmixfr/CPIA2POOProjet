#pragma once

#include <string>
#include "FileManager.h"
#include "Grid.h"

// Gestion du programme : saisie des réponses et lancement du mode choisi
class Program
{
public:
    // Retourne le code de sortie : 0 en cas de succès, 1 en cas d'erreur
    int run();

private:
    // Affiche la question et retourne la ligne saisie (vide si fin de l'entrée)
    std::string prompt(const std::string &question);
    int runConsole(Grid &grid, const std::string &path);
    // Prend possession de la grille
    int runGraphical(Grid *grid);

    FileManager fileManager;
};
