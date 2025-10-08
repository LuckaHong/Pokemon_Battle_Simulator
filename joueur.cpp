#include "Joueur.h"
#include <iostream>

using namespace std;

Joueur::Joueur(const string& nom)
    : Entraineur(nom), badges(0), combatsGagnes(0), combatsPerdus(0) {}

int Joueur::getBadges() const { return badges; }
int Joueur::getCombatsGagnes() const { return combatsGagnes; }
int Joueur::getCombatsPerdus() const { return combatsPerdus; }

void Joueur::ajouterBadge() { ++badges; }
void Joueur::enregistrerVictoire() { ++combatsGagnes; }
void Joueur::enregistrerDefaite() { ++combatsPerdus; }

void Joueur::afficherStatistiques() const {
    cout << "Statistiques de " << nom << " :\n";
    cout << " - Badges : " << badges << "\n";
    cout << " - Victoires : " << combatsGagnes << "\n";
    cout << " - Défaites : " << combatsPerdus << "\n";
}

void Joueur::interagir() const {
    cout << "Le joueur " << nom << " vous salue avec fierté !" << endl;
}
