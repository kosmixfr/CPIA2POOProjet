#include "Fenetre.h"

#include <algorithm>
#include <string>

Fenetre::Fenetre(Game &game, int delai) : game(game), dessin(game.getGrid()), delai(0)
{
    changerDelai(delai);

    int cols = game.getGrid().getWidth();
    int rows = game.getGrid().getHeight();
    // 20 pixels par cellule, moins si la grille ne tient pas à l'écran
    cell = std::min({20.f, 1200.f / cols, 800.f / rows});

    window.create(sf::VideoMode({std::max(1u, static_cast<unsigned>(cols * cell)),
                                 std::max(1u, static_cast<unsigned>(rows * cell))}),
                  "Cocasse");
    window.setFramerateLimit(60);
}

void Fenetre::changerDelai(int nouveau)
{
    delai = std::clamp(nouveau, 20, 5000);
}

void Fenetre::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();
        else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
                window.close();
            else if (key->code == sf::Keyboard::Key::Up)
                changerDelai(delai / 2);
            else if (key->code == sf::Keyboard::Key::Down)
                changerDelai(delai * 2);
        }
    }
}

void Fenetre::shouldUpdate()
{
    if (horloge.getElapsedTime().asMilliseconds() >= delai)
    {
        horloge.restart();
        game.update();
    }
}

void Fenetre::run()
{
    while (window.isOpen())
    {
        handleEvents();
        shouldUpdate();

        std::string titre = "Cocasse - iteration " + std::to_string(game.getIteration()) +
                            " - " + std::to_string(delai) + " ms";
        if (game.isFinished())
            titre += " - termine";
        window.setTitle(titre);

        window.clear(sf::Color::Black);
        dessin.draw(window, 0.f, 0.f, cell);
        window.display();
    }
}
