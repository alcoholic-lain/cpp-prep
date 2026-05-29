#include <iostream>
#include "robot.h"
#include "mission.h"
#include "testing.h"
#include "drone.h"
#include "usine.h"

/*###############################################################################################################
NB :
1. Il est à noter que les attributs des classes à définir ne doivent pas être publics.
2. Utiliser les noms des attributs fournis dans l'énoncé.
3. L'utilisation du polymorphisme est obligatoire
4. Appliquer la syntaxe du langage C++ enseignée lors des séances de cours.
Énoncé :
On désire réaliser une application C++ pour une usine qui utilise des robots dans son espace
afin de déplacer des charges d'un point vers un autre.
Les robots opèrent en respectant des missions de déplacement vers un point donné de l'espace
de l'usine.

Une mission de déplacement est caractérisée par :
• Un identifiant (unique, de type entier)
• x, y (les coordonnées vers lesquels le robot doit se rendre)
• Un état achevé (0 : mission non achevée, 1 : mission achevée).

Chaque robot est caractérisé par :
• Un Libellé (unique, de type string)
• x, y (qui sont les coordonnées de sa position actuelle)
• nbr_max : un nombre maximum de missions que le robot peut faire.
• Un tableau dynamique de nbr_max identifiants des missions qui lui sont affectées : int* Tab_id_mission

N.B : Tous les éléments du tableau seront initialisés à zéro lors de l'instanciation du
robot. Autrement dit, chaque robot commence avec zéro mission. Lorsqu'une mission
est attribuée à un robot, l'identifiant correspondant est ajouté au tableau

Afin de mieux gérer l'encombrement des déplacements des robots, l'usine se dote de drones
qui répondent aux missions de déplacement en volant.

Un drone est un robot caractérisé en plus par :
• Un état : (0 : drone au sol, 1 : drone en vol).
• Un compteur de nombre de drones (sous forme d'un attribut statique).

L'usine est caractérisée par un ensemble de missions de déplacement et un ensemble de robots.

La classe « Usine » permet de faire les opérations suivantes :
1. Ajouter un robot/ drone en garantissant l'unicité.
2. Ajouter une mission de déplacement en garantissant l'unicité
3. Affecter une mission de déplacement donnée par son identifiant à un robot donné par son libellé.
- Cette fonctionnalité permet d'ajouter l'identifiant de la mission dans le tableau des
missions du robot. On demande de surcharger l'opérateur += dans la classe Robot :
Exp : robot r;
mission m;
r += m ;
4. Déplacer un robot/drone donné par son libellé en appliquant les déplacements dx et dy
respectivement sur ces coordonnées x et y :
x = x +dx
y = y + dy
Pour un drone, il faut le mettre en vol (l'état Envol sera changé à 1), lever une
exception s'il est déjà en vol.
5. Sauvegarder dans un fichier le nombre total des drones ainsi que les libellés des drones
en vols

Travail demandé :
1. Complétez la classe robot avec les attributs et les méthodes que vous jugez nécessaires.
2. Implémenter le constructeur de copie, l'opérateur d'affectation et le destructeur seulement dans
la classe robot.
3. Complétez la classe Drone avec les attributs et les méthodes que vous jugez nécessaires.
#################################################################################################################*/

using namespace std;

int main() {
    cout << "exam is running" << endl;
    
    testing();
    
    
    return 0;
}
