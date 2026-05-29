#pragma once
#include "Robot.h"
#include <stdexcept>

class Drone : public Robot
{
public:
    // Constructeur
    Drone(const std::string& libelle = "", int x = 0, int y = 0, int nbr_max = 10);

    // Destructeur
    virtual ~Drone();

    // Getter
    int getEnvol() const;
    static int getNbrDrones();

    // Méthodes
    virtual void deplacer(int dx, int dy) override; // lève exception si déjà en vol
    virtual void afficher() const override;

protected:
    int envol; // 0 : au sol, 1 : en vol

private:
    static int nbrDrones; // compteur statique
};
