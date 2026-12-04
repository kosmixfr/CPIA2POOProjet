#pragma once

#include <optional>
#include <SFML/Graphics.hpp>
#include "Grille.h"
#include "GrilleDrawable.h"

// Seule classe qui manipule la fenêtre SFML : ouverture, titre et dessin
class Affichage
{
public:
    // Ouvre une fenêtre adaptée à la taille de la grille
    explicit Affichage(Grille &grille);

    bool isOpen() const;
    void close();
    std::optional<sf::Event> pollEvent();
    // Met à jour le titre et redessine la grille
    void afficher(int iteration, int delai, bool termine);

private:
    GrilleDrawable dessin;
    float cell; // taille d'une cellule en pixels
    sf::RenderWindow window;
};
