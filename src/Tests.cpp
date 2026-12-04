#include "Tests.h"

#include <iostream>
#include <sstream>
#include <vector>
#include "FileManager.h"
#include "Simulation.h"

bool check_after_iterations(const std::string &initial, const std::string &expected, int iterations)
{
    std::istringstream initIn(initial), expIn(expected);
    const FileManager fichiers;
    Grille *current = fichiers.load(initIn);
    Grille *want = fichiers.load(expIn);

    bool ok = false;
    if (current && want)
    {
        Grille next(current->getWidth(), current->getHeight());
        for (int k = 0; k < iterations; ++k)
            step(*current, next);
        ok = same_state(*current, *want);
    }
    delete current;
    delete want;
    return ok;
}

bool run_tests()
{
    struct Case
    {
        std::string name, initial, expected;
        int iterations;
    };
    const std::string vide = "3 3\n0 0 0\n0 0 0\n0 0 0\n";
    const std::string seule = "3 3\n0 0 0\n0 1 0\n0 0 0\n";
    const std::string blinkerH = "3 3\n0 0 0\n1 1 1\n0 0 0\n";
    const std::string blinkerV = "3 3\n0 1 0\n0 1 0\n0 1 0\n";
    const std::string bloc = "4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n";
    const std::string planeur = "5 5\n0 1 0 0 0\n0 0 1 0 0\n1 1 1 0 0\n0 0 0 0 0\n0 0 0 0 0\n";
    const std::string planeur4 = "5 5\n0 0 0 0 0\n0 0 1 0 0\n0 0 0 1 0\n0 1 1 1 0\n0 0 0 0 0\n";

    const std::vector<Case> cases = {
        {"cellule seule meurt", seule, vide, 1},
        {"blinker : 1 itération -> vertical", blinkerH, blinkerV, 1},
        {"blinker : 2 itérations -> horizontal", blinkerH, blinkerH, 2},
        {"bloc : stable", bloc, bloc, 5},
        {"planeur : 4 itérations -> décalé de (1,1)", planeur, planeur4, 4},
    };

    int total = 0;
    int failures = 0;
    for (const Case &c : cases)
    {
        bool ok = check_after_iterations(c.initial, c.expected, c.iterations);
        std::cout << (ok ? "[OK]   " : "[FAIL] ") << c.name << std::endl;
        ++total;
        if (!ok)
            ++failures;
    }

    // Les fichiers invalides doivent être refusés
    const std::vector<std::string> invalides = {"", "0 3\n", "a b\n", "2 2\n0 1\n", "1 2\n0 2\n", "1 1\n0 1\n"};
    const FileManager fichiers;
    for (const std::string &texte : invalides)
    {
        std::istringstream in(texte);
        Grille *grille = fichiers.load(in);
        std::cout << (!grille ? "[OK]   " : "[FAIL] ") << "fichier invalide refusé" << std::endl;
        ++total;
        if (grille)
            ++failures;
        delete grille;
    }

    std::cout << (total - failures) << "/" << total << " tests réussis" << std::endl;
    return failures == 0;
}
