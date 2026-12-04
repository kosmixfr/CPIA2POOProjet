#pragma once

#include <string>
#include "FileManager.h"
#include "Grille.h"

// Calcule une itération : `current` reçoit l'état suivant (`next` sert de tampon).
// Retourne false si aucune cellule n'a changé (automate stable).
bool step(Grille &current, Grille &next);

// Vrai si les deux grilles ont exactement le même état
bool same_state(Grille &a, Grille &b);

// Mode console : écrit les `iterations` premières générations dans <inputPath>_out/.
// S'arrête plus tôt si l'automate n'évolue plus. Retourne false si l'écriture échoue.
bool run_console(Grille &grille, FileManager &fichiers, const std::string &inputPath, int iterations);
