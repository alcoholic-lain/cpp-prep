#include <iostream>
#include "Usine.h"
using namespace std;

int main()
{
    Usine usine;

    // Ajout de missions
    usine.ajouterMission(new Mission(110, 5, 10));
    usine.ajouterMission(new Mission(120, 15, 20));
    usine.ajouterMission(new Mission(110, 0, 0)); // doublon -> refusé

    // Ajout de robots
    usine.ajouterRobot(new Robot("R1", 0, 0, 5));
    usine.ajouterRobot(new Robot("R2", 2, 3, 5));
    usine.ajouterRobot(new Robot("R1", 0, 0, 5)); // doublon -> refusé

    // Ajout de drones
    usine.ajouterDrone(new Drone("D1", 1, 1, 3));
    usine.ajouterDrone(new Drone("D2", 4, 4, 3));

    // Affectation de missions
    usine.affecterMission("R1", 110);
    usine.affecterMission("R1", 120);

    // Déplacement d'un robot
    usine.deplacer("R1", 3, 4);

    // Déplacement d'un drone (première fois -> ok)
    usine.deplacer("D1", 2, 2);

    // Deuxième déplacement du même drone -> exception
    usine.deplacer("D1", 1, 1);

    // Affichage général
    usine.afficher();

    // Sauvegarde drones en vol
    usine.sauvegarderDronesEnVol("drones_en_vol.txt");

    // Test constructeur de copie Robot
    Robot r1("RCopie", 0, 0, 3);
    Mission m1(200, 10, 10);
    r1 += m1;
    Robot r2(r1); // copie
    r2.afficher();

    // Test opérateur d'affectation Robot
    Robot r3;
    r3 = r1;
    r3.afficher();

    return 0;
}
