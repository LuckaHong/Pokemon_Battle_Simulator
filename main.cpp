#include "Jeu.h"
#include <locale>  // Assurez-vous d'inclure cette bibliothèque

using namespace std;

int main() {
    // Configurer l'encodage en UTF-8 pour le programme
    setlocale(LC_ALL, "fr_FR.UTF-8");

    Jeu jeu;
    jeu.lancer(); // Lance le menu console
    return 0;
}
