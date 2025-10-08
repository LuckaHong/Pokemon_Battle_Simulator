#ifndef JEU_H
#define JEU_H

#include "Joueur.h"
#include "Leader.h"
#include "Maitre.h"
#include "Combat.h"

#include <vector>
#include <memory>

using namespace std;

class Jeu {
private:
    Joueur* joueur;
    vector<Leader*> leaders;
    vector<Maitre*> maitres;
    vector<Interagir*> entitesInteragissables;
    int totalBadgesRequis;

    void afficherMenu();
    void gererAffichageEquipe();
    void gererStatistiques();
    void soignerPokemon();
    void changerOrdrePokemon();
    void combattreLeader();
    void combattreMaitre();
    void gererInteraction();

public:
    Jeu();
    ~Jeu();

    void lancer();
};

#endif
