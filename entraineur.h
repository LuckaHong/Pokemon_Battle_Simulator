#ifndef ENTRAINEUR_H
#define ENTRAINEUR_H

#include <string>
#include <vector>
#include "Pokemon.h"
#include "Interagir.h"

using namespace std;

class Entraineur : public Interagir {
protected:
    string nom;
    vector<Pokemon*> equipe;

public:
    Entraineur(const string& nom);
    virtual ~Entraineur();

    string getNom() const;
    void setNom(const string& nouveauNom);

    vector<Pokemon*>& getEquipe();  
    const vector<Pokemon*>& getEquipe() const;
    void ajouterPokemon(Pokemon* p);
    void afficherEquipe() const;

    virtual void interagir() const override = 0;

    bool aEncoreDesPokemons() const;
    Pokemon* getPokemonActif() const;
    void retirerPokemonActif();
};

#endif // ENTRAINEUR_H
