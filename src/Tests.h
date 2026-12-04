#pragma once

#include <string>

// Simule `iterations` générations depuis `initial` et vérifie que la grille égale `expected`
// (grilles décrites au format des fichiers d'entrée)
bool check_after_iterations(const std::string &initial, const std::string &expected, int iterations);

// Lance tous les tests unitaires : mode 3 du programme
bool run_tests();
