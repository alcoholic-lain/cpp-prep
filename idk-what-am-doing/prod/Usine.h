#pragma once
#include <vector>
#include <string>
#include "Robot.h"
#include "Drone.h"
#include "Mission.h"

class Usine
{
public:
    // Constructeur / Destructeur
    Usine();
    ~Usine();

    // Q6 : Vérifier l'unicité d'un robot par son libellé
    bool robotExiste(const std::string& libelle) const;

    // Q7 : Ajouter un robot s'il n'existe pas
    bool ajouterRobot(Robot* r);

    // Q8 : Ajouter un drone s'il n'existe pas
    bool ajouterDrone(Drone* d);

    // Q9 : Vérifier l'unicité d'une mission par son identifiant
    bool missionExiste(int id) const;

    // Q10 : Ajouter une mission si elle n'existe pas
    bool ajouterMission(Mission* m);

    // Q11 : Affecter une mission à un robot (utilise l'opérateur +=)
    bool affecterMission(const std::string& libelleRobot, int idMission);

    // Q12 : Déplacer un robot/drone par son libellé
    void deplacer(const std::string& libelle, int dx, int dy);

    // Q13 : Sauvegarder drones en vol dans un fichier
    void sauvegarderDronesEnVol(const std::string& nomFichier) const;

    void afficher() const;

protected:
    std::vector<Robot*> robots;   // contient robots et drones (polymorphisme)

private:
    std::vector<Mission*> missions;
};
