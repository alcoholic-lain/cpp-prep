#include <iostream>


using namespace std;


class Rectangle {
    private:
        double hauteur;
        double largeur;
    public:
        void setHauteur(double h) {
            hauteur = h;
        }
        void setLargeur(double l) {
            largeur = l;
        }
        double getHauteur() {
            return hauteur;
        }
        double getLargeur() {
            return largeur;
        }
        double getSurface() {
            return hauteur * largeur;
        }

        Rectangle(double h, double l) {
            this->hauteur = h;
            this->largeur = l;
        }

        Rectangle() {
            this->hauteur = 0;
            this->largeur = 0;
        }
        ~Rectangle() {
            // Destructor
            cout << "Rectangle object is being destroyed" << endl;  
        }

        

};