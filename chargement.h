#ifndef CHARGEMENT_H
#define CHARGEMENT_H

#include "Joueur.h"
#include "Leader.h"
#include "Maitre.h"
#include <map>
#include <string>
#include <vector>

using namespace std;

extern map<string, map<string, double>> typeFaiblesses;

map<string, Pokemon*> chargerTousLesPokemons(const string& cheminFichier);
Joueur* chargerJoueur(const string& cheminFichier, const map<string, Pokemon*>& pokedex);
vector<Leader*> chargerLeaders(const string& cheminFichier, const map<string, Pokemon*>& pokedex);
vector<Maitre*> chargerMaitres(const string& cheminFichier, const map<string, Pokemon*>& pokedex);

#endif 