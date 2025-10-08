#include "Jeu.h"
#include <iostream>

using namespace std;

#include "Chargement.h"

Jeu::Jeu() {
    cout << "POKEMON, ATTRAPEZ LES TOUS ! \n ";
    auto pokedex = chargerTousLesPokemons("pokemon.csv");
    joueur = chargerJoueur("joueur.csv", pokedex);
    leaders = chargerLeaders("leaders.csv", pokedex);
    totalBadgesRequis = leaders.size(); //Le nombre total de badges requis est égal au nombre de leaders
    maitres = chargerMaitres("maitres.csv", pokedex);
}

Jeu::~Jeu() { //destructeur de joueur, leaders, maitres
    delete joueur; 
    for (auto l : leaders) delete l;
    for (auto m : maitres) delete m;
}

void Jeu::afficherMenu() {
    cout << "__________________________________________\n";
    cout << "|              GAMEBOY COLOR               |\n";
    cout << " 1 - Afficher l'équipe\n";
    cout << " 2 - Afficher les statistiques du joueur\n";
    cout << " 3 - Soigner les Pokémon\n";
    cout << " 4 - Changer l'ordre des Pokémon\n";
    cout << " 5 - Affronter un Leader\n";
    cout << " 6 - Affronter un Maître\n";
    cout << " 7 - Interagir avec les entités vaincues\n";
    cout << " 0 - Quitter\n";
    cout << "|__________________________________________| \n";
}

void Jeu::lancer() {
    int choix;
    do {
        afficherMenu();
        cout << "Votre choix : ";
        cin >> choix;
        // Chaque choix décrits ci-dessous permet de faire une action. Ca permet donc d'interagir avec le menu
        switch (choix) {
            case 1: gererAffichageEquipe(); break;
            case 2: gererStatistiques(); break;
            case 3: soignerPokemon(); break;
            case 4: changerOrdrePokemon(); break;
            case 5: combattreLeader(); break;
            case 6: combattreMaitre(); break;
            case 7: gererInteraction(); break;
            case 0: cout << "Fin de la partie" << endl; break;
            default: cout << "Choix invalide" << endl;
        }
    } while (choix != 0);
}

void Jeu::gererAffichageEquipe() {
    joueur->afficherEquipe();
}

void Jeu::gererStatistiques() {
    joueur->afficherStatistiques();
}

void Jeu::soignerPokemon() {
    for (auto& pokemon : joueur->getEquipe()) {
        pokemon->setHP(pokemon->getHPMax());
        cout << pokemon->getNom() << " a été soigné !" << endl;
    }
}

void Jeu::changerOrdrePokemon() {
    const std::vector<Pokemon*>& equipe = joueur->getEquipe();

    if (equipe.size() < 2) {
        cout << "Vous devez avoir au moins deux Pokémon pour changer l'ordre." << endl;
        return;
    }

    cout << "\nOrdre actuel de l'équipe :\n";
    for (size_t i = 0; i < equipe.size(); ++i) {  //Le type "size_t" ne permet que de contenir des valeurs supérieurs ou égal à 0
        cout << i + 1 << ". " << equipe[i]->getNom() << " (HP : " << equipe[i]->getHP() << ")\n";
    }

    size_t index1, index2;
    cout << "Entrez le numéro du premier Pokémon à échanger : ";
    cin >> index1;
    cout << "Entrez le numéro du second Pokémon à échanger : ";
    cin >> index2;

    //Si l'équipe est trop petite ou trop grande on n'échange pas
    if (index1 < 1 || index1 > equipe.size() || index2 < 1 || index2 > equipe.size()) {
        cout << "Index invalide. Annulation du changement." << endl;
        return;
    }

    //Sinon on échange avec la fonction swap
    std::swap(joueur->getEquipe()[index1 - 1], joueur->getEquipe()[index2 - 1]);

    cout << "L'ordre a été mis à jour.\nNouvel ordre :\n";
    joueur->afficherEquipe();
}

void Jeu::combattreLeader() {
    if (!joueur->aEncoreDesPokemons()) {
        cout << "Tous vos Pokémon sont K.O. ! Veuillez les soigner avant de combattre." << endl;
        return;
    }

    if (leaders.empty()) {
        cout << "Tous les Leaders ont été vaincus." << endl;
        return;
    }

    Leader* leader = leaders.back();       //On affronte le dernier leader de la liste s'il y en a toujours un
    cout << "Vous affrontez " << leader->getNom() << " !" << endl;

    Combat combat(joueur, leader);
    combat.lancerCombat();

    if (joueur->aEncoreDesPokemons()) {
        joueur->ajouterBadge();
        entitesInteragissables.push_back(leader);
        leaders.pop_back();     //Si le joueur gagne, on supprimer le dernier leader
    }
}

void Jeu::combattreMaitre() {
    if (!joueur->aEncoreDesPokemons()) {
        cout << "Tous vos Pokémon sont K.O. ! Veuillez les soigner avant de combattre." << endl;
        return;
    }

    //On vérifie que le joueur a tous les badges avant de pouvoir affronter les maîtres
    if (joueur->getBadges() < totalBadgesRequis) {
        cout << "Vous n'avez pas encore tous les badges." << endl;
        return;
    }

    if (maitres.empty()) {
        cout << "Tous les Maîtres ont été vaincus." << endl;
        return;
    }

    Maitre* maitre = maitres.back();        //On affronte le dernier leader de la liste s'il y en a toujours un
    cout << "Vous affrontez le Maître " << maitre->getNom() << " !" << endl;

    Combat combat(joueur, maitre);
    combat.lancerCombat();

    if (joueur->aEncoreDesPokemons()) {
        entitesInteragissables.push_back(maitre);
        maitres.pop_back();     //Si le joueur gagne, on supprimer le dernier leader
    }
}

void Jeu::gererInteraction() {
    std::vector<Interagir*> interactifs;

    //On ajoute les Pokémon du joueur qui ne sont pas KO
    for (Pokemon* p : joueur->getEquipe()) {
        if (!p->isKO()) {
            interactifs.push_back(static_cast<Interagir*>(p)); // ✅ Cast explicite ici
        }
    }

    //On ajoute les entraîneurs vaincus
    for (Interagir* e : entitesInteragissables) {
        interactifs.push_back(e);
    }

    if (interactifs.empty()) {
        cout << "Aucune entité disponible pour l’interaction." << endl;
        return;
    }

    cout << "\nEntités disponibles pour interaction :" << endl;
    for (size_t i = 0; i < interactifs.size(); ++i) {
        Pokemon* poke = dynamic_cast<Pokemon*>(interactifs[i]);     //On essaie de convertir l'entité en un pointeur vers un Pokémon
        Entraineur* ent = dynamic_cast<Entraineur*>(interactifs[i]);       //OU on essaie de convertir l'entité en un pointeur vers un Pokémon

        cout << i + 1 << ". ";
        //On affiche le nom du pokemon ou de l'entraîneur en fonction duquel a été converti auparavant
        if (poke) cout << poke->getNom() << " (Pokémon)" << endl;
        else if (ent) cout << ent->getNom() << " (Entraîneur)" << endl;
        else cout << "Entité inconnue" << endl;
    }

    int choix;
    cout << "Entrez le numéro de l'entité à interagir (0 pour annuler) : ";
    cin >> choix;

    //Si le choix ne fait pas partie des possibilités, on annule
    if (choix < 1 || choix > (int)interactifs.size()) {
        cout << "Interaction annulée." << endl;
        return;
    }


    interactifs[choix - 1]->interagir();
}
