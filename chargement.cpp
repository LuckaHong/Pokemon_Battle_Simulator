#include "Chargement.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

//map des faiblesses avec leurs coefficients map<clé,valeur>
map<string, map<string, double>> typeFaiblesses = {
    {"Feu", {{"Eau", 2.0}, {"Roche", 2.0}, {"Sol", 2.0}, {"Plante", 0.5}, {"Glace", 0.5}, {"Insecte", 0.5}, {"Acier", 0.5}, {"Fée", 0.5}}},
    {"Eau", {{"Plante", 2.0}, {"Électrik", 2.0}, {"Feu", 0.5}, {"Glace", 0.5}, {"Acier", 0.5}}},
    {"Plante", {{"Feu", 2.0}, {"Glace", 2.0}, {"Poison", 2.0}, {"Vol", 2.0}, {"Insecte", 2.0}, {"Sol", 0.5}, {"Eau", 0.5}, {"Roche", 0.5}}},
    {"Électrik", {{"Sol", 2.0}, {"Vol", 0.5}, {"Acier", 0.5}, {"Électrik", 0.5}}},
    {"Glace", {{"Feu", 2.0}, {"Combat", 2.0}, {"Roche", 2.0}, {"Acier", 2.0}, {"Plante", 0.5}, {"Glace", 0.5}}},
    {"Combat", {{"Vol", 2.0}, {"Psy", 2.0}, {"Fée", 2.0}, {"Roche", 0.5}, {"Insecte", 0.5}, {"Ténèbres", 0.5}}},
    {"Poison", {{"Sol", 2.0}, {"Psy", 2.0}, {"Plante", 0.5}, {"Fée", 0.5}, {"Combat", 0.5}, {"Poison", 0.5}, {"Insecte", 0.5}}},
    {"Sol", {{"Eau", 2.0}, {"Plante", 2.0}, {"Glace", 2.0}, {"Poison", 0.5}, {"Roche", 0.5}}},
    {"Vol", {{"Électrik", 2.0}, {"Glace", 2.0}, {"Roche", 2.0}, {"Plante", 0.5}, {"Combat", 0.5}, {"Insecte", 0.5}}},
    {"Psy", {{"Insecte", 2.0}, {"Spectre", 2.0}, {"Ténèbres", 2.0}, {"Combat", 0.5}, {"Psy", 0.5}}},
    {"Insecte", {{"Feu", 2.0}, {"Vol", 2.0}, {"Roche", 2.0}, {"Plante", 0.5}, {"Combat", 0.5}, {"Sol", 0.5}}},
    {"Roche", {{"Eau", 2.0}, {"Plante", 2.0}, {"Combat", 2.0}, {"Sol", 2.0}, {"Acier", 0.5}, {"Feu", 0.5}, {"Vol", 0.5}, {"Poison", 0.5}, {"Normal", 0.5}}},
    {"Spectre", {{"Spectre", 2.0}, {"Ténèbres", 2.0}, {"Poison", 0.5}, {"Insecte", 0.5}}},
    {"Dragon", {{"Glace", 2.0}, {"Dragon", 2.0}, {"Fée", 2.0}, {"Feu", 0.5}, {"Eau", 0.5}, {"Électrik", 0.5}, {"Plante", 0.5}}},
    {"Ténèbres", {{"Combat", 2.0}, {"Insecte", 2.0}, {"Fée", 2.0}, {"Spectre", 0.5}, {"Psy", 0.5}, {"Ténèbres", 0.5}}},
    {"Acier", {{"Feu", 2.0}, {"Combat", 2.0}, {"Sol", 2.0}, {"Normal", 0.5}, {"Plante", 0.5}, {"Glace", 0.5}, {"Vol", 0.5}, {"Psy", 0.5}, {"Insecte", 0.5}, {"Roche", 0.5}, {"Dragon", 0.5}, {"Acier", 0.5}, {"Fée", 0.5}}},
    {"Fée", {{"Poison", 2.0}, {"Acier", 2.0}, {"Combat", 0.5}, {"Insecte", 0.5}, {"Ténèbres", 0.5}, {"Dragon", 0.5}, {"Fée", 0.5}}},
    {"Normal", {{"Combat", 2.0}, {"Spectre", 0.0}}}
};

//Cette méthode permettra d'ajouter les pokemon aux entraineurs et joueur et appliquant la classe correspondant au type du pokemon
Pokemon* creerCopiePokemon(const Pokemon* original) {
    const vector<string>& types = original->getTypes();
    if (types[0] == "Feu")
        return new PokemonFeu(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Eau")
        return new PokemonEau(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Plante")
        return new PokemonPlante(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Électrik")
        return new PokemonElectrik(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Glace")
        return new PokemonGlace(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Combat")
        return new PokemonCombat(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Poison")
        return new PokemonPoison(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Sol")
        return new PokemonSol(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Vol")
        return new PokemonVol(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Psy")
        return new PokemonPsy(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Insecte")
        return new PokemonInsecte(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Roche")
        return new PokemonRoche(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Spectre")
        return new PokemonSpectre(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Dragon")
        return new PokemonDragon(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Ténèbres")
        return new PokemonTenebres(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Acier")
        return new PokemonAcier(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Fée")
        return new PokemonFee(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);
    if (types[0] == "Normal")
        return new PokemonNormal(original->getNom(), original->getHP(), original->getAttaque(), original->getPuissance(), types[1]);

    return nullptr;
    
}

map<string, Pokemon*> chargerTousLesPokemons(const string& cheminFichier) {
    map<string, Pokemon*> pokedex;
    ifstream file(cheminFichier);       // Ouvre le fichier CSV du joueur
    string ligne;       
    getline(file, ligne);       // Ce getline permet d'ignorer la première ligne 

    while (getline(file, ligne)) {   //ss= stringstream 
        stringstream ss(ligne);     // Permet d'extraire les champs un par un qui sont séparés par des virgules
        string nom, type1, type2, hpStr, attaque, puissanceStr;
        getline(ss, nom, ',');      //Les getline permettent d'obtenir les données des pokemon
        getline(ss, type1, ',');
        getline(ss, type2, ',');
        getline(ss, hpStr, ',');
        getline(ss, attaque, ',');
        getline(ss, puissanceStr, ',');

        int hp = stoi(hpStr);
        int puissance = stoi(puissanceStr);

        
        if (type1 == "Feu") {
            pokedex[nom] = new PokemonFeu(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Eau") {
            pokedex[nom] = new PokemonEau(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Plante") {
            pokedex[nom] = new PokemonPlante(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Électrik") {
            pokedex[nom] = new PokemonElectrik(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Glace") {
            pokedex[nom] = new PokemonGlace(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Combat") {
            pokedex[nom] = new PokemonCombat(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Poison") {
            pokedex[nom] = new PokemonPoison(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Sol") {
            pokedex[nom] = new PokemonSol(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Vol") {
            pokedex[nom] = new PokemonVol(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Psy") {
            pokedex[nom] = new PokemonPsy(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Insecte") {
            pokedex[nom] = new PokemonInsecte(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Roche") {
            pokedex[nom] = new PokemonRoche(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Spectre") {
            pokedex[nom] = new PokemonSpectre(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Dragon") {
            pokedex[nom] = new PokemonDragon(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Ténèbres") {
            pokedex[nom] = new PokemonTenebres(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Acier") {
            pokedex[nom] = new PokemonAcier(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Fée") {
            pokedex[nom] = new PokemonFee(nom, hp, attaque, puissance, type2);
        }
        else if (type1 == "Normal") {
            pokedex[nom] = new PokemonNormal(nom, hp, attaque, puissance, type2);
        }
        else {
            cout << "Type non supporté : " << type1 << " pour " << nom << endl;
        }
    }

    return pokedex;
}

Joueur* chargerJoueur(const string& cheminFichier, const map<string, Pokemon*>& pokedex) {
    ifstream file(cheminFichier);               // Ouvre le fichier CSV du joueur
    string ligne;
    getline(file, ligne);                       // Ce getline permet d'ignorer la première ligne 
    getline(file, ligne);                       // Lit la ligne suivante (données du joueur)

    stringstream ss(ligne);                     // Permet d'extraire les champs un par un qui sont séparés par des virgules
    string nom;
    getline(ss, nom, ',');                      // Premier champ : nom du joueur

    auto* joueur = new Joueur(nom);  

    string nomPoke;
    for (int i = 0; i < 6; ++i) {               // Les 6 colonnes suivantes sont les noms des Pokémon du joueur
        getline(ss, nomPoke, ',');
        if (pokedex.count(nomPoke)) {           // On vérifie que ce Pokémon existe dans le pokédex
            joueur->ajouterPokemon(creerCopiePokemon(pokedex.at(nomPoke)));
        }
    }

    return joueur;                            
}


vector<Leader*> chargerLeaders(const string& cheminFichier, const map<string, Pokemon*>& pokedex) {
    vector<Leader*> leaders;
    ifstream file(cheminFichier);
    string ligne;
    getline(file, ligne); // header

    while (getline(file, ligne)) {
        stringstream ss(ligne);
        string nom, gymnase, badge;
        getline(ss, nom, ',');
        getline(ss, gymnase, ',');
        getline(ss, badge, ',');

        auto* leader = new Leader(nom, gymnase, badge);
        string nomPoke;
        while (getline(ss, nomPoke, ',')) {
            if (pokedex.count(nomPoke)) {
                leader->ajouterPokemon(creerCopiePokemon(pokedex.at(nomPoke)));
            }
        }
        leaders.push_back(leader);
    }

    return leaders;
}

vector<Maitre*> chargerMaitres(const string& cheminFichier, const map<string, Pokemon*>& pokedex) {
    vector<Maitre*> maitres;
    ifstream file(cheminFichier);
    string ligne;
    getline(file, ligne); // header

    while (getline(file, ligne)) {
        stringstream ss(ligne);
        string nom;
        getline(ss, nom, ',');

        auto* maitre = new Maitre(nom);
        string nomPoke;
        while (getline(ss, nomPoke, ',')) {
            if (pokedex.count(nomPoke)) {
                maitre->ajouterPokemon(creerCopiePokemon(pokedex.at(nomPoke)));
            }
        }
        maitre->boosterEquipe();
        maitres.push_back(maitre);
    }

    return maitres;
}
