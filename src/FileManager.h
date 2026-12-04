#pragma once

#include <filesystem>
#include <iostream>
#include <string>
#include "Grille.h"

// Lecture et écriture des grilles.
// Format : "<lignes> <colonnes>" puis la matrice de 0 et de 1 séparés par des espaces.
class FileManager
{
public:
    // Retourne une nouvelle grille (à libérer avec delete), ou nullptr si le contenu est invalide
    Grille *load(std::istream &in) const;
    // Idem depuis un fichier ; nullptr aussi si le fichier ne peut pas être ouvert
    Grille *load(const std::string &path) const;
    // Écrit la grille au même format
    void save(Grille &grille, std::ostream &out) const;

    // Crée le dossier <inputPath>_out et y supprime les anciens résultats
    bool prepareOutput(const std::string &inputPath);
    // Écrit iter_<k>.txt dans ce dossier (après prepareOutput). Retourne false en cas d'échec
    bool saveIteration(Grille &grille, int k) const;

private:
    std::filesystem::path iterationPath(int k) const;

    std::filesystem::path outputDir;
};
