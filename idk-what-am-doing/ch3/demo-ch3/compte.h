#include <iostream>
using namespace std;

class Compte {
    double solde;
    int ref;
    public:
        Compte(){ref=0; solde=0;}
        Compte(int r , double s ) {ref=r;solde=s;}
        ~Compte(){cout << "je suis un destructeur"  << endl;}
};