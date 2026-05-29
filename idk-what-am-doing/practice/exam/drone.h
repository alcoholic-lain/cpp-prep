#ifndef DRONE_H
#define DRONE_H
#include <string>
#include "robot.h"
using namespace std ;
/*
Un drone est un robot caractérisé en plus par :
• Un état : (0 : drone au sol, 1 : drone en vol).
• Un compteur de nombre de drones (sous forme d'un attribut statique).
3. Complétez la classe Drone avec les attributs et les méthodes que vous jugez nécessaires.
*/

class Drone : public Robot {
public:
    
    void setEtat(int a){etat=a;}
    void setDc(int a){dc=a;}
    int getEtat(){return etat;}
    int  getDc(){return dc;}


    void virtual deplacer(float dx, float dy){
        try {
            if(etat==1) { throw string("drone est deja en vol") ;}
            x = x + dx;
            y = y + dy;
            etat=1;
        }catch(string &msg){
            cout<<msg<<endl;
        }
            
        
    };
        


    Drone():Robot(){etat=0;dc++;}
    Drone(string l,float a,float b,int n,int e):Robot(l,a,b,n){etat=e;dc++;}
    ~Drone() {cout<< "D-d called"<<endl;}

private:
    int etat; //(0 : drone au sol, 1 : drone en vol).
    static int dc ;
};
#endif // DRONE_H
