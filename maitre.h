#ifndef MAITRE_H
#define MAITRE_H

#include "Entraineur.h"

using namespace std;

class Maitre : public Entraineur {
public:
    Maitre(const string& nom);
    void boosterEquipe();

    void interagir() const override;
};

#endif
