#pragma once

#include <string>
#include "FileManager.h"
#include "Grille.h"

// Gestion du programme : saisie des réponses et lancement du mode choisi
class Program
{
public:
    // Retourne le code de sortie : 0 en cas de succès, 1 en cas d'erreur
    int run();

private:
    // Affiche la question et retourne la ligne saisie (vide si fin de l'entrée)
    std::string demander(const std::string &question);
    int runConsole(Grille &grille, const std::string &path);
    // Prend possession de la grille
    int runGraphique(Grille *grille);

    FileManager fichiers;
};
