#ifndef ROBOT_H
#define ROBOT_H
#include <iostream>
#include <string>
#include"mission.h"
using namespace std ;

/*
NB :
1. Il est à noter que les attributs des classes à définir ne doivent pas être publics.
2. Utiliser les noms des attributs fournis dans l'énoncé.
3. L’utilisation du polymorphisme est obligatoire
4. Appliquer la syntaxe du langage C++ enseignée lors des séances de cours.

Chaque robot est caractérisé par :
• Un Libellé (unique, de type string)
• x, y (qui sont les coordonnées de sa position actuelle)
• nbr_max : un nombre maximum de missions que le robot peut faire.
• Un tableau dynamique de nbr_max identifiants des missions qui lui sont affectées : int* Tab_id_mission

N.B : Tous les éléments du tableau seront initialisés à zéro lors de l’instanciation du
robot. Autrement dit, chaque robot commence avec zéro mission. Lorsqu’une mission
est attribuée à un robot, l’identifiant correspondant est ajouté au tableau.

1. Complétez la classe robot avec les attributs et les méthodes que vous jugez nécessaires.
2. Implémenter le constructeur de copie, l’opérateur d’affectation et le destructeur seulement dans
la classe robot.
*/














class Robot {
    public:
        //getters 
        float getX(){return x;}
        float getY(){return y;}
        string getLibelle(){return libelle;}
        int getNbmax(){return nbr_max;}
        //setters
        void setX(float a){x=a;}
        void setY(float b){y=b;}
        void setLibelle(string &l){libelle=l;}
        void setNbmax(int n){nbr_max=n;}

        Robot(){libelle="";x=0;y=0;nbr_max=0; Tab_id_mission = nullptr; }
        Robot(string l,float a , float b ,int  n){
            libelle=l;x=a;y=b;nbr_max=n; 
            Tab_id_mission = new int[nbr_max]; 
            for(int i=0;i<nbr_max;++i){
                Tab_id_mission[i]=0;
            }
        }
        Robot(Robot &o){
            libelle=o.libelle;x=o.x;y=o.y;nbr_max=o.nbr_max; 
            //delete Tab_id_mission; seulemtn ds l'op d'affectation !
            Tab_id_mission = new int[o.nbr_max]; 
            for(int i=0;i<o.nbr_max;++i){
                Tab_id_mission[i]=o.Tab_id_mission[i];
            }
        }
        Robot& operator=(Robot& o){
            libelle=o.libelle;x=o.x;y=o.y;nbr_max=o.nbr_max; 
            delete Tab_id_mission;
            Tab_id_mission = new int[o.nbr_max]; 
            for(int i=0;i<o.nbr_max;++i){
                Tab_id_mission[i]=o.Tab_id_mission[i];
            }
            return *this;
        }


        void virtual deplacer(float dx, float dy){
            x = x + dx;
            y = y + dy;

        } ;
        Robot& operator+=(Mission& m){
            int find=0;
            while(find<nbr_max && Tab_id_mission[find]!=0){
                find++;
            }
            if (find<nbr_max){
                Tab_id_mission[find]=m.getId(); //mission id shoud be !=0
            }else{
                cout << "tab est complet !"<< endl;
            }
            return *this;

        };
        ~Robot(){delete Tab_id_mission;cout<<"D-r called"<<endl;}
        

    private:
        string libelle; //unique
        
        int nbr_max;
        int *Tab_id_mission;
    protected:
        float x , y;

};
#endif // ROBOT_H
