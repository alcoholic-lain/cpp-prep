#ifndef MISSION_H
#define MISSION_H
#include <string>
using namespace std ;
/*
Une mission de déplacement est caractérisée par :
• Un identifiant (unique, de type entier)
• x, y (les coordonnées vers lesquels le robot doit se rendre)
• Un état achevé (0 : mission non achevée, 1 : mission achevée).
4. Complétez la classe Mission avec la déclaration des attributs et des méthodes nécessaires. 
*/




class Mission {
public:
    
    int getId(){return id;}
    void setId(int a){id = a;}
    float getX(){return x;}
    float getY(){return y;}
    void setX(float a){x=a;}
    void setY(float b){y=b;}
    void setEtat(int a){etat=a;}
    int getEtat(){return etat;}



    Mission(){etat=0;id=0;x=0;y=0;}
    Mission(int i , float a , float b , int e) {id=i;x=a;y=b;etat=e;}
    




private:
    
    int id;
    float x,y;
    int etat; //(0 : mission non achevée, 1 : mission achevée)
};
#endif // MISSION_H
