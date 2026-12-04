#pragma once

// Règle de calcul de l'état d'une cellule (peut être redéfinie par héritage)
class Regle
{
public:
    virtual ~Regle() = default;
    // Retourne true si la cellule est vivante à l'itération suivante
    virtual bool prochainEtat(bool vivante, int voisinesVivantes) const = 0;
};

class RegleConway : public Regle
{
public:
    bool prochainEtat(bool vivante, int voisinesVivantes) const override;
};
