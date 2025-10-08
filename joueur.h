#ifndef JOUEUR_H
#define JOUEUR_H

#include "Entraineur.h"

using namespace std;

class Joueur : public Entraineur {
private:
    int badges;
    int combatsGagnes;
    int combatsPerdus;

public:
    Joueur(const std::string& nom);

    int getBadges() const;
    int getCombatsGagnes() const;
    int getCombatsPerdus() const;

    void ajouterBadge();
    void enregistrerVictoire();
    void enregistrerDefaite();

    void afficherStatistiques() const;

    void interagir() const override;
};

#endif
