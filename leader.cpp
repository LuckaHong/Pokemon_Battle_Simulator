#include "Leader.h"
#include <iostream>

using namespace std;

Leader::Leader(const string& nom, const string& gymnase, const string& badge)
    : Entraineur(nom), gymnase(gymnase), badge(badge) {}

string Leader::getGymnase() const { return gymnase; }
string Leader::getBadge() const { return badge; }

void Leader::interagir() const {
    cout << "Le fameux leader " << nom << " du grand gymnase " << gymnase
         << " vous remet avec honneur le magnifique badge " << badge << "." << endl;
}
