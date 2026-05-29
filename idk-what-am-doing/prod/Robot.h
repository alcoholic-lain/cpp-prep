#pragma once
#include <string>
#include "Mission.h"

class Robot
{
private:
    std::string libelle; // identifiant unique
    int* tabIdMission;   // tableau dynamique des id de missions

protected:
    int x;
    int y;
    int nbr_max; // nombre maximum de missions

public:
    // Constructeur
    Robot(const std::string& libelle = "", int x = 0, int y = 0, int nbr_max = 10);

    // Règle de trois
    Robot(const Robot& other);            // Constructeur de copie
    Robot& operator=(const Robot& other); // Opérateur d'affectation
    virtual ~Robot();                     // Destructeur

    // Getters
    std::string getLibelle() const;
    int getX() const;
    int getY() const;
    int getNbrMax() const;
    int* getTabIdMission() const;

    // Setters
    void setLibelle(const std::string& libelle);
    void setX(int x);
    void setY(int y);

    // Méthodes
    virtual void deplacer(int dx, int dy);
    Robot& operator+=(Mission& m); // Ajoute l'id de la mission au 1er zéro du tableau

    virtual void afficher() const;
};
