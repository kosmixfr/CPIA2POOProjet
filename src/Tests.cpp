#include "Tests.h"

#include <iostream>
#include <sstream>
#include <vector>
#include "FileManager.h"
#include "Simulation.h"

bool check_after_iterations(const std::string &initial, const std::string &expected, int iterations)
{
    std::istringstream initIn(initial), expIn(expected);
    const FileManager fileManager;
    Grid *current = fileManager.load(initIn);
    Grid *want = fileManager.load(expIn);

    bool ok = false;
    if (current && want)
    {
        Grid next(current->getWidth(), current->getHeight());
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
    const std::string empty = "3 3\n0 0 0\n0 0 0\n0 0 0\n";
    const std::string single = "3 3\n0 0 0\n0 1 0\n0 0 0\n";
    const std::string blinkerH = "3 3\n0 0 0\n1 1 1\n0 0 0\n";
    const std::string blinkerV = "3 3\n0 1 0\n0 1 0\n0 1 0\n";
    const std::string block = "4 4\n0 0 0 0\n0 1 1 0\n0 1 1 0\n0 0 0 0\n";
    const std::string glider = "5 5\n0 1 0 0 0\n0 0 1 0 0\n1 1 1 0 0\n0 0 0 0 0\n0 0 0 0 0\n";
    const std::string glider4 = "5 5\n0 0 0 0 0\n0 0 1 0 0\n0 0 0 1 0\n0 1 1 1 0\n0 0 0 0 0\n";

    const std::vector<Case> cases = {
        {"single cell dies", single, empty, 1},
        {"blinker: 1 iteration -> vertical", blinkerH, blinkerV, 1},
        {"blinker: 2 iterations -> horizontal", blinkerH, blinkerH, 2},
        {"block: stable", block, block, 5},
        {"glider: 4 iterations -> shifted by (1,1)", glider, glider4, 4},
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
    const std::vector<std::string> invalidInputs = {"", "0 3\n", "a b\n", "2 2\n0 1\n", "1 2\n0 2\n", "1 1\n0 1\n"};
    const FileManager fileManager;
    for (const std::string &text : invalidInputs)
    {
        std::istringstream in(text);
        Grid *grid = fileManager.load(in);
        std::cout << (!grid ? "[OK]   " : "[FAIL] ") << "invalid file rejected" << std::endl;
        ++total;
        if (grid)
            ++failures;
        delete grid;
    }

    std::cout << (total - failures) << "/" << total << " tests passed" << std::endl;
    return failures == 0;
}
