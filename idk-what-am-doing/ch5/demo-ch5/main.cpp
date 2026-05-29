#include <iostream>
using namespace std;

class Employe {
    private:
        string nom, prenom;
        float salaireBase;

    public:
        Employe() : nom(""), prenom(""), salaireBase(0) {}
        Employe(string n, string p, float s) : nom(n), prenom(p), salaireBase(s) {}
        ~Employe() { cout << "~Employe (" << nom << ")\n"; }

        string getNom()     { return nom; }
        string getPrenom()  { return prenom; }
        float  getSalaire() { return salaireBase; }

        void saisir() {
            cout << "Nom : ";    cin >> nom;
            cout << "Prenom : "; cin >> prenom;
            salaireBase = 0;
            while (salaireBase <= 0) {
                cout << "Salaire : ";
                cin >> salaireBase;
            }
        }

        void afficher() {
            cout << "Nom     : " << nom         << "\n"
                 << "Prenom  : " << prenom      << "\n"
                 << "Salaire : " << salaireBase  << "\n";
        }
};


class Ouvrier : public Employe {
    private:
        int heuresSupp;

    public:
        Ouvrier() : heuresSupp(0) {}
        Ouvrier(string n, string p, float s, int h) : Employe(n, p, s), heuresSupp(h) {}
        ~Ouvrier() { cout << "~Ouvrier (" << getNom() << ")\n"; }

        void saisir() {
            Employe::saisir();
            cout << "Heures sup : ";
            cin >> heuresSupp;
        }

        void afficher() {
            Employe::afficher();
            cout << "Heures sup : " << heuresSupp << "\n";
        }
};


int main() {
    Employe e1("Lain", "Iwakura", 2000);

    Employe e2;
    e2.saisir();

    Ouvrier o1;
    o1.saisir();

    cout << "\n--- Employe (parametric) ---\n"; e1.afficher();
    cout << "\n--- Employe (saisie) ---\n";     e2.afficher();
    cout << "\n--- Ouvrier (saisie) ---\n";     o1.afficher();

    cout << "\n--- end of main: destructors fire ---\n";
}