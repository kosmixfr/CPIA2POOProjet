#include "Regle.h"

bool RegleConway::prochainEtat(bool vivante, int voisinesVivantes) const
{
    if (voisinesVivantes == 3)
        return true;
    return vivante && voisinesVivantes == 2;
}
