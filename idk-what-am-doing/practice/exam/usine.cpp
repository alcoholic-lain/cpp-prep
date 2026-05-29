#include "usine.h"
#include <iostream>

/*
L’usine est caractérisée par un ensemble de missions de déplacement et un ensemble de robots.
La classe « Usine » permet de faire les opérations suivantes :
1. Ajouter un robot/ drone en garantissant l’unicité.
2. Ajouter une mission de déplacement en garantissant l’unicité
3. Affecter une mission de déplacement donnée par son identifiant à un robot donné par
son libellé.
- Cette fonctionnalité permet d’ajouter l’identifiant de la mission dans le tableau des
missions du robot. On demande de surcharger l’opérateur += dans la classe Robot :
Exp : robot r;
mission m;
r += m ;
4. Déplacer un robot/drone donné par son libellé en appliquant les déplacements dx et dy
respectivement sur ces coordonnées x et y :
x = x +dx
y = y + dy
Pour un drone, il faut le mettre en vol (l’état Envol sera changé à 1), lever une
exception s’il est déjà en vol.
5. Sauvegarder dans un fichier le nombre total des drones ainsi que les libellés des drones
en vols.
*/
