#ifndef COMPTE_H
#define COMPTE_H
#include <iostream>
using namespace std;
class Compte
{
     protected:
        long RIB;
        double solde;

    public:
        Compte();
        Compte(long,double);
        virtual~Compte();
        /*
        // without virtual :
        Compte* compte = new CompteCourant();
                delete compte;  // Only Compte::~Compte() called, 
                                // CompteCourant::~CompteCourant() is skipped!

        // with virtual : 
        Compte* compte = new CompteCourant();
                delete compte;  // ✓ CompteCourant::~CompteCourant() called first,
                                // then Compte::~Compte() called (proper cleanup)
        */

        long GetRIB() const { return RIB; }
        void SetRIB(long val) { RIB = val; }
        double Getsolde() const { return solde; }
        void Setsolde(double val) { solde = val; }

        void deposer(double);
        bool retirer(double);
        virtual void afficher() const;
        /*about const :
            void constFunc() const { }
            void nonConstFunc() { }
            // Non-const object:
            MyClass obj;
            obj.constFunc();      // ✓ Works
            obj.nonConstFunc();   // ✓ Works
            //Const object:
            const MyClass obj;
            obj.constFunc();      // ✓ Works
            obj.nonConstFunc();   // ERROR - cannot call non-const on const

            Why? A const object promises not to be modified. 
            Only const functions respect that promise, so only they're allowed to be called.

        */




};

#endif // COMPTE_H
