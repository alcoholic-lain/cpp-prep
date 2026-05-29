#include "Robot.h"
#include <iostream>
using namespace std;

// Constructeur
Robot::Robot(const string& libelle, int x, int y, int nbr_max)
    : libelle(libelle), x(x), y(y), nbr_max(nbr_max)
{
    tabIdMission = new int[nbr_max];
    for (int i = 0; i < nbr_max; i++)
        tabIdMission[i] = 0;
}

// Constructeur de copie
Robot::Robot(const Robot& other)
    : libelle(other.libelle), x(other.x), y(other.y), nbr_max(other.nbr_max)
{
    tabIdMission = new int[nbr_max];
    for (int i = 0; i < nbr_max; i++)
        tabIdMission[i] = other.tabIdMission[i];
}

// Opérateur d'affectation
Robot& Robot::operator=(const Robot& other)
{
    if (this != &other)
    {
        delete[] tabIdMission;
        libelle  = other.libelle;
        x        = other.x;
        y        = other.y;
        nbr_max  = other.nbr_max;

        tabIdMission = new int[nbr_max];
        for (int i = 0; i < nbr_max; i++)
            tabIdMission[i] = other.tabIdMission[i];
    }
    return *this;
}

// Destructeur
Robot::~Robot()
{
    delete[] tabIdMission;
}

// Getters
string Robot::getLibelle() const { return libelle; }
int Robot::getX() const { return x; }
int Robot::getY() const { return y; }
int Robot::getNbrMax() const { return nbr_max; }
int* Robot::getTabIdMission() const { return tabIdMission; }

// Setters
void Robot::setLibelle(const string& libelle) { this->libelle = libelle; }
void Robot::setX(int x) { this->x = x; }
void Robot::setY(int y) { this->y = y; }

// Déplacer
void Robot::deplacer(int dx, int dy)
{
    x += dx;
    y += dy;
}

// Opérateur +=  : ajoute l'id de la mission au premier zéro trouvé dans tabIdMission
Robot& Robot::operator+=(Mission& m)
{
    for (int i = 0; i < nbr_max; i++)
    {
        if (tabIdMission[i] == 0)
        {
            tabIdMission[i] = m.getId();
            return *this;
        }
    }
    // Tableau plein : on ne fait rien (on pourrait lever une exception)
    cout << "Tableau des missions plein pour le robot : " << libelle << endl;
    return *this;
}

void Robot::afficher() const
{
    cout << "Robot [libelle=" << libelle
         << ", x=" << x << ", y=" << y
         << ", nbr_max=" << nbr_max << "]" << endl;
    cout << "  Missions : ";
    for (int i = 0; i < nbr_max; i++)
        cout << tabIdMission[i] << " ";
    cout << endl;
}
