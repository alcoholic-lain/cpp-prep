#include "Usine.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace std;

// Constructeur
Usine::Usine() {}

// Destructeur
Usine::~Usine()
{
    for (Robot* r : robots)
        delete r;
    for (Mission* m : missions)
        delete m;
}

// Q6 : Vérifier l'unicité d'un robot par son libellé
bool Usine::robotExiste(const string& libelle) const
{
    for (const Robot* r : robots)
    {
        if (r->getLibelle() == libelle)
            return true;
    }
    return false;
}

// Q7 : Ajouter un robot s'il n'existe pas
bool Usine::ajouterRobot(Robot* r)
{
    if (robotExiste(r->getLibelle()))
    {
        cout << "Robot '" << r->getLibelle() << "' existe déjà." << endl;
        return false;
    }
    robots.push_back(r);
    return true;
}

// Q8 : Ajouter un drone s'il n'existe pas
bool Usine::ajouterDrone(Drone* d)
{
    if (robotExiste(d->getLibelle()))
    {
        cout << "Drone '" << d->getLibelle() << "' existe déjà." << endl;
        return false;
    }
    robots.push_back(d); // polymorphisme : Drone* stocké comme Robot*
    return true;
}

// Q9 : Vérifier l'unicité d'une mission par son identifiant
bool Usine::missionExiste(int id) const
{
    for (const Mission* m : missions)
    {
        if (m->getId() == id)
            return true;
    }
    return false;
}

// Q10 : Ajouter une mission si elle n'existe pas
bool Usine::ajouterMission(Mission* m)
{
    if (missionExiste(m->getId()))
    {
        cout << "Mission avec id=" << m->getId() << " existe déjà." << endl;
        return false;
    }
    missions.push_back(m);
    return true;
}

// Q11 : Affecter une mission à un robot via l'opérateur +=
bool Usine::affecterMission(const string& libelleRobot, int idMission)
{
    // Chercher le robot
    Robot* robot = nullptr;
    for (Robot* r : robots)
    {
        if (r->getLibelle() == libelleRobot)
        {
            robot = r;
            break;
        }
    }
    if (robot == nullptr)
    {
        cout << "Robot '" << libelleRobot << "' introuvable." << endl;
        return false;
    }

    // Chercher la mission
    Mission* mission = nullptr;
    for (Mission* m : missions)
    {
        if (m->getId() == idMission)
        {
            mission = m;
            break;
        }
    }
    if (mission == nullptr)
    {
        cout << "Mission avec id=" << idMission << " introuvable." << endl;
        return false;
    }

    // Affecter via l'opérateur +=
    *robot += *mission;
    return true;
}

// Q12 : Déplacer un robot/drone par son libellé (polymorphisme)
void Usine::deplacer(const string& libelle, int dx, int dy)
{
    for (Robot* r : robots)
    {
        if (r->getLibelle() == libelle)
        {
            try
            {
                r->deplacer(dx, dy); // appel polymorphique
            }
            catch (const runtime_error& e)
            {
                cout << "Erreur déplacement : " << e.what() << endl;
            }
            return;
        }
    }
    cout << "Robot/Drone '" << libelle << "' introuvable." << endl;
}

// Q13 : Sauvegarder dans un fichier le nombre total de drones et les libellés des drones en vol
void Usine::sauvegarderDronesEnVol(const string& nomFichier) const
{
    ofstream fichier(nomFichier);
    if (!fichier.is_open())
    {
        cout << "Impossible d'ouvrir le fichier : " << nomFichier << endl;
        return;
    }

    // Compter les drones et identifier ceux en vol
    int totalDrones = 0;
    vector<string> dronesEnVol;

    for (const Robot* r : robots)
    {
        // Tentative de cast dynamique pour identifier les drones
        const Drone* d = dynamic_cast<const Drone*>(r);
        if (d != nullptr)
        {
            totalDrones++;
            if (d->getEnvol() == 1)
                dronesEnVol.push_back(d->getLibelle());
        }
    }

    fichier << "Nombre total de drones : " << totalDrones << endl;
    fichier << "Drones en vol :" << endl;
    for (const string& libelle : dronesEnVol)
        fichier << "  - " << libelle << endl;

    fichier.close();
    cout << "Sauvegarde effectuée dans : " << nomFichier << endl;
}

void Usine::afficher() const
{
    cout << "=== Usine ===" << endl;
    cout << "Robots/Drones :" << endl;
    for (const Robot* r : robots)
        r->afficher();
    cout << "Missions :" << endl;
    for (const Mission* m : missions)
        m->afficher();
}
