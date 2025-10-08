#ifndef POKEMON_H
#define POKEMON_H

#include "Interagir.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

class Pokemon : public Interagir {
    protected:
        string nom;
        vector<string> types;
        int hp;
        int hpMax;
        string attaque;
        int puissance;
        map<string, double> faiblesses;
        bool estKO;  //Attribut pour marquer si le Pokémon est KO
    
    public:
        //Constructeur
        Pokemon(string nom, vector<string> types, int hp, string attaque, int puissance, map<string, double> faiblesses);
    
        //Destructeur 
        ~Pokemon();
    
        //Getters
        string getNom() const;
        vector<string> getTypes() const;
        int getHP() const;
        int getHPMax() const;
        string getAttaque() const;
        int getPuissance() const;
        map<string, double> getFaiblesses() const;
    
        //Setters
        void setHP(int newHP);
        void setPuissance(int newPuissance);
    
        //Méthode d'affichage
        virtual void afficherInfos() const;
    
        //Méthodes pour gérer l'état KO
        bool isKO() const { return estKO; }
        void setKO(bool valeur) { estKO = valeur; }
    
        virtual void interagir() const = 0;

        void ajouterFaiblessesDuType(const std::string& type);

    };
    

class PokemonFeu : public Pokemon {
    public:
        PokemonFeu(string nom, int hp, string attaque, int puissance, string secondType);
        void interagir() const override;    
        void attaqueFeu() const;
};
    
class PokemonEau : public Pokemon {
public:
    PokemonEau(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueEau() const;
};
    
class PokemonPlante : public Pokemon {
public:
    PokemonPlante(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaquePlante() const;
};
    
class PokemonElectrik : public Pokemon {
public:
    PokemonElectrik(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueElectrik() const;
};
    
class PokemonGlace : public Pokemon {
public:
    PokemonGlace(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueGlace() const;
};
    
class PokemonCombat : public Pokemon {
public:
    PokemonCombat(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueCombat() const;
};
    
class PokemonPoison : public Pokemon {
public:
    PokemonPoison(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaquePoison() const;
};
    
class PokemonSol : public Pokemon {
public:
    PokemonSol(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueSol() const;
};
    
class PokemonVol : public Pokemon {
public:
    PokemonVol(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueVol() const;
};
    
class PokemonPsy : public Pokemon {
public:
    PokemonPsy(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaquePsy() const;
};
    
class PokemonInsecte : public Pokemon {
public:
    PokemonInsecte(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueInsecte() const;
};
   
class PokemonRoche : public Pokemon {
public:
    PokemonRoche(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueRoche() const;
};
    
class PokemonSpectre : public Pokemon {
public:
    PokemonSpectre(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueSpectre() const;
};
    
class PokemonDragon : public Pokemon {
public:
    PokemonDragon(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueDragon() const;
};
    
class PokemonTenebres : public Pokemon {
public:
    PokemonTenebres(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueTenebres() const;
};
    
class PokemonAcier : public Pokemon {
public:
    PokemonAcier(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueAcier() const;
};
    
class PokemonFee : public Pokemon {
public:
    PokemonFee(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueFee() const;
};

// POKEMON NORMAL
class PokemonNormal : public Pokemon {
public:
    PokemonNormal(string nom, int hp, string attaque, int puissance, string secondType);
    void interagir() const override;
    void attaqueNormal() const;
};

#endif
