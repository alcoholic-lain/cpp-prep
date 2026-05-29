#ifndef USINE_H
#define USINE_H
#include<iostream>
#include <string>
#include <vector>
#include "robot.h"
#include "drone.h"
#include "mission.h"
#include <fstream>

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
using namespace std ;

class Usine {
    public:
        void ajouterR(Robot *r){
            if(searchR(r->getLibelle())==TR.end()){
                TR.push_back(r);
            }else{
                cout <<"robot deja exist"<<endl;
            }
                
        }
        void ajouterD(Drone *r){
            if(searchR(r->getLibelle())==TR.end()){
                TR.push_back(r);
            }else{
                cout <<"drone deja exist"<<endl;
            }
                
        }

        vector<Mission>::iterator searchM(int id){
            for(vector<Mission>::iterator it = this->TM.begin(); it != TM.end() ; ++it){
                if(it->getId()==id){
                    return it;
                }
            }
            return TM.end();
        }


        vector<Robot*>::iterator searchR(string l){
            for(vector<Robot*>::iterator it = TR.begin(); it != TR.end() ; ++it){
                if((*it)->getLibelle()==l){
                    return it;
                }
            }
            return TR.end();
        }

        void ajouter(Mission& m){
            if(m.getId()!=0 && searchM(m.getId())==TM.end()){
                TM.push_back(m);
                
            }else{
                cout<<"err : id de mission = 0 ou elle deja exit";
            }
            
        }


        void deplacer(string l,float dx , float dy){
            vector<Robot*>::iterator ri = searchR(l);
            if(ri!= TR.end()){
                (*ri)->deplacer(dx,dy);
            }else{
                cout << "err : robot  nexist pas !"<<endl ;
            }
        }


        void affecter(string l,int m){
            vector<Robot*>::iterator ri = searchR(l);
            vector<Mission>::iterator mi = searchM(m);
            if(mi!=TM.end() && ri!= TR.end()){
                **ri += *mi ;
            }else{
                cout << "err : robot ou mission nexist pas !"<<endl ;
            }
        }
        

        void sauvegarder(string &filename){
            ofstream file;
            file.open(filename);
          
            int DC;
            
            for(vector<Robot*>::iterator it = TR.begin() ; it!=TR.end();++it){
                if(typeid(**it)==typeid(Drone)){
                    Drone *d = static_cast<Drone*>(*it);
                    DC = d->getDc();        
                    if(d->getEtat()==1){
                        file << d->getLibelle() << "\n";
                    }
                }
                
            }

            file <<"il y a "<<DC<< " drone(s) on totale";
        }

        void lirefichier(string &file){
            ifstream f;
            f.open(file);
            string line;
            while(getline(f,line)){
                cout << "   "<<line<<endl;
            }
        }
        

    

    private:
        vector<Robot*> TR;
        vector<Mission> TM;
    
};
#endif // USINE_H
