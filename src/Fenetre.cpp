#include "Fenetre.h"

#include <algorithm>

Fenetre::Fenetre(Game &game, int delai) : game(game), delai(0), affichage(game.getGrid())
{
    changerDelai(delai);
}

void Fenetre::changerDelai(int nouveau)
{
    delai = std::clamp(nouveau, 20, 5000);
}

void Fenetre::handleEvents()
{
    while (const std::optional event = affichage.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            affichage.close();
        else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
                affichage.close();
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
    while (affichage.isOpen())
    {
        handleEvents();
        shouldUpdate();
        affichage.afficher(game.getIteration(), delai, game.isFinished());
    }
}
