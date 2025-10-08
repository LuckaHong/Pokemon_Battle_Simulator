#include "Entraineur.h"
#include <iostream>

using namespace std;

Entraineur::Entraineur(const string& nom) : nom(nom) {}

Entraineur::~Entraineur() {
    for (auto p : equipe) {
        delete p;
    }
}

string Entraineur::getNom() const {
    return nom;
}

void Entraineur::setNom(const string& nouveauNom) {
    nom = nouveauNom;
}

vector<Pokemon*>& Entraineur::getEquipe() {
    return equipe;
}

const vector<Pokemon*>& Entraineur::getEquipe() const {
    return equipe;
}

void Entraineur::ajouterPokemon(Pokemon* p) {
    if (equipe.size() < 6) {
        equipe.push_back(p); //push_back permet d'ajouter un élément à la fin d'un vecteur
    } else {
        cout << "Équipe complète (6 Pokémon max)." << endl;
    }
}

void Entraineur::afficherEquipe() const {
    cout << "Équipe de " << nom << " :" << endl;
    for (size_t i = 0; i < equipe.size(); ++i) {
        cout << "- " << equipe[i]->getNom() << " (HP: " << equipe[i]->getHP() << ")" << endl;
    }
}

bool Entraineur::aEncoreDesPokemons() const {
    for (const auto& p : equipe) {
        if (p->getHP() > 0)
            return true;
    }
    return false;
}

Pokemon* Entraineur::getPokemonActif() const {
    //Le pokemon actif est le 1er pokemon qu'on rencontre qui a plus de 0 HP
    for (const auto& p : equipe) {
        if (p->getHP() > 0)
            return p;
    }
    return nullptr;
}

void Entraineur::retirerPokemonActif() {
    Pokemon* actif = getPokemonActif();
    if (actif != nullptr) {
        actif->setHP(0);  //On met les HP à 0 pour marquer le pokemon comme K.O.
        actif->setKO(true);
        cout << actif->getNom() << " est maintenant KO !" << endl;
    }
}
