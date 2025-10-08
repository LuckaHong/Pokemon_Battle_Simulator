#include "Maitre.h"
#include <iostream>

using namespace std;

Maitre::Maitre(const string& nom)
    : Entraineur(nom) {}

void Maitre::boosterEquipe() {
    for (auto& p : equipe) {
        int originalPuissance = p->getPuissance();
        int nouvellePuissance = static_cast<int>(originalPuissance * 1.25); //On multiplie les dégâts par 1.25 puis on le transforme en int avec static_cast
        p->setPuissance(nouvellePuissance);
    }
}

void Maitre::interagir() const {
    cout << "Le maître Pokémon " << nom << " reconnaît avec sincérité votre très grand talent." << endl;
}
