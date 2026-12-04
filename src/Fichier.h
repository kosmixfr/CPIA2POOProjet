#pragma once

#include <iostream>
#include <string>
#include "Grille.h"

// Format : "<lignes> <colonnes>" puis la matrice de 0 et de 1 séparés par des espaces.

// Retourne une nouvelle grille (à libérer avec delete), ou nullptr si le contenu est invalide
Grille *load_grille_stream(std::istream &in);
// Idem depuis un fichier ; nullptr aussi si le fichier ne peut pas être ouvert
Grille *load_grille(const std::string &path);
// Écrit la grille au même format
void save_grille(Grille &grille, std::ostream &out);
