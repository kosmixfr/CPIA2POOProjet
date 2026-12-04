#include "Program.h"

#include <cstdlib>
#include <iostream>

#include "Fenetre.h"
#include "Fichier.h"
#include "Jeu.h"
#include "Simulation.h"
#include "Tests.h"

int Program::run()
{
    std::string mode = demander("Mode (1 = graphique, 2 = console, 3 = tests) : ");
    if (mode == "3")
        return run_tests() ? 0 : 1;
    if (mode != "1" && mode != "2")
    {
        std::cerr << "Mode invalide" << std::endl;
        return 1;
    }

    std::string path = demander("Fichier d'entrée : ");
    Grille *grille = load_grille(path);
    if (!grille)
    {
        std::cerr << "Fichier introuvable ou invalide : " << path << std::endl;
        return 1;
    }

    if (mode == "1")
        return runGraphique(grille);

    int code = runConsole(*grille, path);
    delete grille;
    return code;
}

std::string Program::demander(const std::string &question)
{
    std::cout << question << std::flush;
    std::string reponse;
    std::getline(std::cin, reponse);
    return reponse;
}

int Program::runConsole(Grille &grille, const std::string &path)
{
    int iterations = std::atoi(demander("Nombre d'itérations : ").c_str()); // 0 si ce n'est pas un nombre
    if (iterations <= 0)
    {
        std::cerr << "Nombre d'itérations invalide" << std::endl;
        return 1;
    }
    if (!run_console(grille, path, iterations))
    {
        std::cerr << "Impossible d'écrire les résultats" << std::endl;
        return 1;
    }
    return 0;
}

int Program::runGraphique(Grille *grille)
{
    Game game(grille); // game libère la grille, y compris en cas d'erreur

    std::string saisie = demander("Délai en ms [200] : ");
    int delai = saisie.empty() ? 200 : std::atoi(saisie.c_str());
    if (delai <= 0)
    {
        std::cerr << "Délai invalide" << std::endl;
        return 1;
    }

    Fenetre fenetre(game, delai);
    fenetre.run();
    return 0;
}
