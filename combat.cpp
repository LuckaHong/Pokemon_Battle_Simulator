#include "Combat.h"
#include <iostream>

using namespace std;

Combat::Combat(Entraineur* joueur, Entraineur* adversaire)
    : joueur(joueur), adversaire(adversaire) {}

void soignerEquipe(Entraineur* entraineur) {
    for (Pokemon* p : entraineur->getEquipe()) {
        p->setHP(p->getHPMax());
        p->setKO(false);
    }
}

void Combat::lancerCombat() {
    cout << "\nDébut du combat entre " << joueur->getNom() << " et " << adversaire->getNom() << " !" << endl;

    //Tant que le joueur et son adversaire ont des pokemon, on continue le combat sinon on arrête
    while (joueur->aEncoreDesPokemons() && adversaire->aEncoreDesPokemons()) {
        Pokemon* pokeJoueur = joueur->getPokemonActif();
        Pokemon* pokeAdverse = adversaire->getPokemonActif();

        if (!pokeJoueur || !pokeAdverse) break;

        //Tour du joueur(il attaque en premier)
        tourAttaque(pokeJoueur, pokeAdverse);

        //On vérifie si le pokemon est K.O.
        if (pokeAdverse->getHP() <= 0) {
            cout << pokeAdverse->getNom() << " est K.O. !" << endl;
            pokeAdverse->setKO(true);
        }

        //On récupère une nouvelle voir le pokemon actif pour le cas où le pokemon est K.O.
        pokeAdverse = adversaire->getPokemonActif();

        //Tour de l'adversaire d'attaquer si son pokemon actif n'est pas K.O.
        if (pokeAdverse && pokeAdverse->getHP() > 0) {
            tourAttaque(pokeAdverse, pokeJoueur);

            //On vérifie si le pokemon du joueur est K.O.
            if (pokeJoueur->getHP() <= 0) {
                cout << pokeJoueur->getNom() << " est K.O. !" << endl;
                pokeJoueur->setKO(true);
            }
        }
    }

    //Si le joueur gagne : 
    // Le dynamic_cast vérifie si le joueur est bien du type joueur car la méthode enregistrerVictoire fait partie de cette classe
    if (joueur->aEncoreDesPokemons()) {
        cout << "\nVictoire de " << joueur->getNom() << " !" << endl;
        if (Joueur* j = dynamic_cast<Joueur*>(joueur)) j->enregistrerVictoire();
        if (Joueur* j = dynamic_cast<Joueur*>(adversaire)) j->enregistrerDefaite(); //ligne pas réellement nécessaire comme on ne regarde que les statistiques du joueur
    } else {
    //Si le joueur perd :
        cout << "\nVictoire de " << adversaire->getNom() << " !" << endl;
        if (Joueur* j = dynamic_cast<Joueur*>(joueur)) {
            j->enregistrerDefaite();
            soignerEquipe(adversaire);
        }
        if (Joueur* j = dynamic_cast<Joueur*>(adversaire)) j->enregistrerVictoire();
    }
}

void Combat::tourAttaque(Pokemon* attaquant, Pokemon* defenseur) {
    double multiplicateur = calculerMultiplicateur(attaquant, defenseur);
    int degats = static_cast<int>(attaquant->getPuissance() * multiplicateur); 
    //Dégâts prend en compte la faiblesse
    int newHP = defenseur->getHP() - degats;
    defenseur->setHP(max(0, newHP));

    afficherResume(attaquant, defenseur, degats);
}
// recuperer multiplicateur plutot que calculer
double Combat::calculerMultiplicateur(const Pokemon* attaquant, const Pokemon* defenseur) {
    double multiplicateur = 1.0;

    //Si le type de l'attaquant est dans les faiblesseurs du défenseur, on prend le coéfficient 
    // de faiblesse au type de l'attaquant que l'on utilisera pour multiplier les dégâts de l'attaque

    if (defenseur->getFaiblesses().count(attaquant->getTypes()[0])) {
        multiplicateur = defenseur->getFaiblesses().at(attaquant->getTypes()[0]);
    }

    return multiplicateur;
}


void Combat::afficherResume(Pokemon* attaquant, Pokemon* defenseur, int degats) {
    cout << attaquant->getNom() << " utilise " << attaquant->getAttaque()
         << " et inflige " << degats << " dégâts à " << defenseur->getNom()
         << " (HP restant : " << defenseur->getHP() << ")" << endl;
}
