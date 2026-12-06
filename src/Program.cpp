#include "Program.h"

#include <cstdlib>
#include <iostream>

#include "Game.h"
#include "Simulation.h"
#include "Tests.h"
#include "Window.h"

int Program::run()
{
    std::string mode = prompt("Mode (1 = graphical, 2 = console, 3 = tests): ");
    if (mode == "3")
        return run_tests() ? 0 : 1;
    if (mode != "1" && mode != "2")
    {
        std::cerr << "Invalid mode" << std::endl;
        return 1;
    }

    std::string path = prompt("Input file: ");
    Grid *grid = fileManager.load(path);
    if (!grid)
    {
        std::cerr << "File not found or invalid: " << path << std::endl;
        return 1;
    }

    if (mode == "1")
        return runGraphical(grid);

    int code = runConsole(*grid, path);
    delete grid;
    return code;
}

std::string Program::prompt(const std::string &question)
{
    std::cout << question << std::flush;
    std::string response;
    std::getline(std::cin, response);
    return response;
}

int Program::runConsole(Grid &grid, const std::string &path)
{
    int iterations = std::atoi(prompt("Number of iterations: ").c_str()); // 0 si ce n'est pas un nombre
    if (iterations <= 0)
    {
        std::cerr << "Invalid number of iterations" << std::endl;
        return 1;
    }
    if (!run_console(grid, fileManager, path, iterations))
    {
        std::cerr << "Failed to write results" << std::endl;
        return 1;
    }
    return 0;
}

int Program::runGraphical(Grid *grid)
{
    Game game(grid); // game libère la grille, y compris en cas d'erreur

    std::string input = prompt("Delay in ms [200]: ");
    int delay = input.empty() ? 200 : std::atoi(input.c_str());
    if (delay <= 0)
    {
        std::cerr << "Invalid delay" << std::endl;
        return 1;
    }

    Window window(game, delay);
    window.run();
    return 0;
}
