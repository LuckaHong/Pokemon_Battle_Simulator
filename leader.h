#ifndef LEADER_H
#define LEADER_H

#include "Entraineur.h"

using namespace std;

class Leader : public Entraineur {
private:
    string gymnase;
    string badge;

public:
    Leader(const string& nom, const string& gymnase, const string& badge);

    string getGymnase() const;
    string getBadge() const;

    void interagir() const override;
};

#endif
