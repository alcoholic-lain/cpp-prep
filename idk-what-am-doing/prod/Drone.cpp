#include "Drone.h"
#include <iostream>
#include <stdexcept>
using namespace std;

// Initialisation du membre statique
int Drone::nbrDrones = 0;

// Constructeur
Drone::Drone(const string& libelle, int x, int y, int nbr_max)
    : Robot(libelle, x, y, nbr_max), envol(0)
{
    nbrDrones++;
}

// Destructeur
Drone::~Drone()
{
    nbrDrones--;
}

// Getter
int Drone::getEnvol() const { return envol; }

int Drone::getNbrDrones() { return nbrDrones; }

// Déplacer : met le drone en vol, lève une exception s'il est déjà en vol
void Drone::deplacer(int dx, int dy)
{
    if (envol == 1)
        throw runtime_error("Le drone est déjà en vol !");

    envol = 1;
    x += dx;
    y += dy;
}

void Drone::afficher() const
{
    cout << "Drone [libelle=" << getLibelle()
         << ", x=" << x << ", y=" << y
         << ", envol=" << envol << "]" << endl;
}
