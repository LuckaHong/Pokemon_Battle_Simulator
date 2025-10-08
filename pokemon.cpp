#include "pokemon.h"
#include "Chargement.h"

using namespace std;

Pokemon::Pokemon(string nom, vector<string> types, int hp, string attaque, int puissance, map<string, double> faiblesses)
    : nom(nom), types(types), hp(hp), hpMax(hp), attaque(attaque), puissance(puissance), faiblesses(faiblesses), estKO(false) {}


Pokemon::~Pokemon() {}

//Getters
string Pokemon::getNom() const {
    return nom;
}

vector<string> Pokemon::getTypes() const {
    return types;
}

int Pokemon::getHP() const {
    return hp;
}

int Pokemon::getHPMax() const {
    return hpMax;
}

string Pokemon::getAttaque() const {
    return attaque;
}

int Pokemon::getPuissance() const {
    return puissance;
}

map<string, double> Pokemon::getFaiblesses() const {
    return faiblesses;
}

//Setters
void Pokemon::setHP(int newHP) {
    if (newHP <= 0) {
        hp = 0;
        estKO = true;
    } else {
        hp = newHP;
        estKO = false;
    }
}

void Pokemon::setPuissance(int newPuissance) {
    puissance = newPuissance;
}

// Affichage des infos
void Pokemon::afficherInfos() const {
    cout << "Nom : " << nom << endl;
    cout << "Types : ";
    for (const string& type : types) {
        cout << type << " ";
    }
    cout << endl;
    cout << "HP : " << hp << endl;
    cout << "Attaque : " << attaque << " (" << puissance << " dégâts)" << endl;
    cout << "Faiblesses : ";
    for (const auto& faiblesse : faiblesses) {
        cout << faiblesse.first << " (" << faiblesse.second << ") ";
    }
    cout << endl;
}

void Pokemon::ajouterFaiblessesDuType(const std::string& type) {
    if (typeFaiblesses.count(type)) { //si type est dans les faiblesses du pokemon :
        //On prend les types d'attaque et les coefficients du type grâce au map typeFaiblesses
        for (const auto& [attaque, coef] : typeFaiblesses[type]) {
            if (faiblesses.count(attaque)) {    //On regarde si chaque attaque est présent dans les faiblesses du pokemon
                faiblesses[attaque] *= coef;    //Si oui, on on mulitplie l'ancien coéffient par celui qu'on a relevé 
            } else {
                faiblesses[attaque] = coef;     //Sinon on l'ajoute
            }
        }
    }
}

// POKEMON FEU
PokemonFeu::PokemonFeu(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Feu", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Feu")) {

    const vector<string>& t = getTypes(); //On fait une copie des types du pokemon pour ajouter les faiblesses

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonFeu::interagir() const {
    cout << "Je suis un Pokémon de type Feu ! Faites attention aux attaques d'eau !" << endl;
}

void PokemonFeu::attaqueFeu() const {
    cout << getNom() << " lance une attaque de feu !" << endl;
}

// POKEMON EAU
PokemonEau::PokemonEau(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Eau", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Eau")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonEau::interagir() const {
    cout << "Je suis un Pokémon de type Eau ! Les attaques de type Plante me font mal !" << endl;
}

void PokemonEau::attaqueEau() const {
    cout << getNom() << " lance une attaque d'eau !" << endl;
}

// POKEMON PLANTE
PokemonPlante::PokemonPlante(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Plante", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Plante")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonPlante::interagir() const {
    cout << "Je suis un Pokémon de type Plante ! Attention aux attaques de Feu !" << endl;
}

void PokemonPlante::attaquePlante() const {
    cout << getNom() << " lance une attaque de plante !" << endl;
}

// POKEMON ELECTRIK
PokemonElectrik::PokemonElectrik(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Électrik", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Électrik")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonElectrik::interagir() const {
    cout << "Je suis un Pokémon de type Électrik ! Attention aux attaques de type Sol !" << endl;
}

void PokemonElectrik::attaqueElectrik() const {
    cout << getNom() << " utilise une attaque électrique !" << endl;
}

// POKEMON GLACE
PokemonGlace::PokemonGlace(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Glace", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Glace")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonGlace::interagir() const {
    cout << "Je suis un Pokémon de type Glace ! Attention aux attaques de Feu !" << endl;
}

void PokemonGlace::attaqueGlace() const {
    cout << getNom() << " utilise une attaque glacée !" << endl;
}

// POKEMON COMBAT
PokemonCombat::PokemonCombat(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Combat", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Combat")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonCombat::interagir() const {
    cout << "Je suis un Pokémon de type Combat ! Attaquez-moi si vous osez !" << endl;
}

void PokemonCombat::attaqueCombat() const {
    cout << getNom() << " utilise une attaque de Combat !" << endl;
}

// POKEMON POISON
PokemonPoison::PokemonPoison(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Poison", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Poison")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonPoison::interagir() const {
    cout << "Je suis un Pokémon de type Poison ! Méfiez-vous des attaques Sol !" << endl;
}

void PokemonPoison::attaquePoison() const {
    cout << getNom() << " lance une attaque de Poison !" << endl;
}

// POKEMON SOL
PokemonSol::PokemonSol(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Sol", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Sol")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonSol::interagir() const {
    cout << "Je suis un Pokémon de type Sol ! Fragile face à l'Eau !" << endl;
}

void PokemonSol::attaqueSol() const {
    cout << getNom() << " utilise une attaque de Sol !" << endl;
}

// POKEMON VOL
PokemonVol::PokemonVol(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Vol", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Vol")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonVol::interagir() const {
    cout << "Je suis un Pokémon de type Vol ! Gare aux attaques Électrik !" << endl;
}

void PokemonVol::attaqueVol() const {
    cout << getNom() << " fonce en piqué avec une attaque Vol !" << endl;
}

// POKEMON PSY
PokemonPsy::PokemonPsy(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Psy", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Psy")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonPsy::interagir() const {
    cout << "Je suis un Pokémon de type Psy ! Attention aux attaques Spectre !" << endl;
}

void PokemonPsy::attaquePsy() const {
    cout << getNom() << " utilise une attaque Psy !" << endl;
}

// POKEMON INSECTE
PokemonInsecte::PokemonInsecte(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Insecte", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Insecte")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonInsecte::interagir() const {
    cout << "Je suis un Pokémon de type Insecte ! Les attaques Feu me font mal !" << endl;
}

void PokemonInsecte::attaqueInsecte() const {
    cout << getNom() << " utilise une attaque de type Insecte !" << endl;
}

// POKEMON ROCHE
PokemonRoche::PokemonRoche(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Roche", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Roche")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonRoche::interagir() const {
    cout << "Je suis un Pokémon de type Roche ! Fragile face à l'Eau !" << endl;
}

void PokemonRoche::attaqueRoche() const {
    cout << getNom() << " lance une attaque de roche !" << endl;
}

// POKEMON SPECTRE
PokemonSpectre::PokemonSpectre(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Spectre", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Spectre")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonSpectre::interagir() const {
    cout << "Je suis un Pokémon de type Spectre ! Attention, je suis insaisissable !" << endl;
}

void PokemonSpectre::attaqueSpectre() const {
    cout << getNom() << " utilise une attaque Spectre !" << endl;
}

// POKEMON DRAGON
PokemonDragon::PokemonDragon(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Dragon", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Dragon")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonDragon::interagir() const {
    cout << "Je suis un Pokémon de type Dragon ! Attention aux attaques Fée !" << endl;
}

void PokemonDragon::attaqueDragon() const {
    cout << getNom() << " utilise une attaque de Dragon !" << endl;
}

// POKEMON TENEBRES
PokemonTenebres::PokemonTenebres(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Ténèbres", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Ténèbres")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonTenebres::interagir() const {
    cout << "Je suis un Pokémon de type Ténèbres ! Attention aux attaques de Combat !" << endl;
}

void PokemonTenebres::attaqueTenebres() const {
    cout << getNom() << " utilise une attaque de Ténèbres !" << endl;
}

// POKEMON ACIER
PokemonAcier::PokemonAcier(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Acier", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Acier")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonAcier::interagir() const {
    cout << "Je suis un Pokémon de type Acier ! Les attaques de Feu sont ma faiblesse !" << endl;
}

void PokemonAcier::attaqueAcier() const {
    cout << getNom() << " utilise une attaque d'Acier !" << endl;
}

// POKEMON FEE
PokemonFee::PokemonFee(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Fée", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Fée")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonFee::interagir() const {
    cout << "Je suis un Pokémon de type Fée ! Fragile face à l'Acier !" << endl;
}

void PokemonFee::attaqueFee() const {
    cout << getNom() << " utilise une attaque de Fée !" << endl;
}

// POKEMON NORMAL
PokemonNormal::PokemonNormal(string nom, int hp, string attaque, int puissance, string secondType)
    : Pokemon(nom, {"Normal", secondType.empty() ? "" : secondType}, hp, attaque, puissance, typeFaiblesses.at("Normal")) {

    const vector<string>& t = getTypes();

    // Si le Pokémon a un second type, ajouter ses faiblesses
    if (t.size() > 1 && !t[1].empty()) {
        ajouterFaiblessesDuType(t[1]);
    }
}

void PokemonNormal::interagir() const {
    cout << "Je suis un Pokémon de type Normal ! Fragile face au type Combat !" << endl;
}

void PokemonNormal::attaqueNormal() const {
    cout << getNom() << " utilise une attaque de type Normal !" << endl;
}
