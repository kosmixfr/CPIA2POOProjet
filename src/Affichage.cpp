#include "Affichage.h"

#include <algorithm>
#include <string>

Affichage::Affichage(Grille &grille) : dessin(grille)
{
    int cols = grille.getWidth();
    int rows = grille.getHeight();
    // 20 pixels par cellule, moins si la grille ne tient pas à l'écran
    cell = std::min({20.f, 1200.f / cols, 800.f / rows});

    window.create(sf::VideoMode({std::max(1u, static_cast<unsigned>(cols * cell)),
                                 std::max(1u, static_cast<unsigned>(rows * cell))}),
                  "Cocasse");
    window.setFramerateLimit(60);
}

bool Affichage::isOpen() const { return window.isOpen(); }

void Affichage::close() { window.close(); }

std::optional<sf::Event> Affichage::pollEvent() { return window.pollEvent(); }

void Affichage::afficher(int iteration, int delai, bool termine)
{
    std::string titre = "Cocasse - iteration " + std::to_string(iteration) +
                        " - " + std::to_string(delai) + " ms";
    if (termine)
        titre += " - termine";
    window.setTitle(titre);

    window.clear(sf::Color::Black);
    dessin.draw(window, 0.f, 0.f, cell);
    window.display();
}
