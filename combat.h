#ifndef COMBAT_H
#define COMBAT_H

#include "Entraineur.h"
#include "Joueur.h"
#include "Leader.h"
#include "Maitre.h"
#include "Pokemon.h"

using namespace std;

class Combat {
public:
    Combat(Entraineur* joueur, Entraineur* adversaire);
    void lancerCombat();

private:
    Entraineur* joueur;
    Entraineur* adversaire;

    void tourAttaque(Pokemon* attaquant, Pokemon* defenseur);
    double calculerMultiplicateur(const Pokemon* attaquant, const Pokemon* defenseur);
    void afficherResume(Pokemon* attaquant, Pokemon* defenseur, int degats);
};

#endif
