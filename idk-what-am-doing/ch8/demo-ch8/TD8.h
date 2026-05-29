#ifndef TD8_H
#define TD8_H
#include <iostream>
#include <vector>
#include <fstream>
#include<string>
using namespace std;
/*
On souhaite développer une application destinée à gérer un ensemble de notes
textuelles. Une note peut par exemple correspondre au compte-rendu d’une réunion.


Une note est caractérisée par un identifiant, objet, une description et la date de prise
de la note.


Un tag est une note qui en plus contient le nom de la personne taguée (concernée par
cette note).




*/




//Une note est caractérisée par un identifiant, objet, une description et la date de prise de la note.

class Note {
    private:
    int id;
    string objet;
    string desc;
    string date;
    public :
        int getId(){return id;}
        void setId(int a){id =a;}
        string getDesc(){return desc;}
        void setDesc(string d){desc=d;}
        string getDate(){return date;}
        void setDate(string s){date=s;}
        string getO(){return objet;}



        Note(){id=0;objet="";date="";desc="";}
        Note(int i , string o , string d, string da){id=i;objet=o;desc=d;date=da;}


        
        


};



//Un tag est une note qui en plus contient le nom de la personne taguée (concernée par cette note).
class Tag : public Note{
    private:
    string nom;
    public:
    string getN(){return nom;}
    Tag():Note(){nom="idk";}
    Tag(int i , string o , string d, string da,string n) : Note(i,o,d,da){nom=n;}
    ~Tag(){cout <<"D-t"<<endl;}

};




/*
La classe NotesManager permet de gérer l’ensemble des notes et des tags.


1. Implémenter toutes les classes.
La classe NotesManager répond aux besoins suivants :
2. Ajouter une note. Une exception sera levée si l’identificateur de la note à
ajouter existe déjà (Vérification d’unicité).
3. Ajouter un tag. Une exception sera levée si l’identificateur du tag à ajouter
existe déjà (Vérification d’unicité).


4. Enregistrer dans un fichier texte, l’ensemble des notes ayant le même objet
donné en paramètre. Le fichier doit porter comme nom l’objet de la note.
5. Afficher les descriptions des notes enregistrées lors d’une réunion
précédente donnée par son objet
*/




class NoteManager{
    inline static vector<Note*> TabNote;
    public:
        vector<Note*>::iterator searchN(int id){
            for(vector<Note*>::iterator it = TabNote.begin() ; it != TabNote.end();++it){
                if(id == (*it)->getId()){return it;}

            }
            return TabNote.end();
        }
         vector<Note*>::iterator searchT(int id){
            for(vector<Note*>::iterator it = TabNote.begin() ; it != TabNote.end();++it){
                if(id == (*it)->getId() and typeid(**it)==typeid(Tag)){return it;}

            }
            return TabNote.end();
        }
        void ajouterN(Note *n){
            if (searchN(n->getId())== TabNote.end()){
                TabNote.push_back(n);
                
            }else{
                cout << "Note already exist"<<endl;
            }
        }

        void ajouterT(Tag *n){
            if (searchN(n->getId())== TabNote.end()){
                TabNote.push_back( n);
                
            }else{
                cout << "Tag already exist"<<endl;
            }
        }

        void sauvegarder(string o){
            ofstream f;
            f.open(o + ".txt");
            for(vector<Note*>::iterator it = TabNote.begin();it!=TabNote.end();++it){
                if((*it)->getO()==o){
                    f <<"id : " <<(*it)->getId()<< endl;
                    
                    f <<"description : "<<(*it)->getDesc() <<endl;
                    f <<"date : "<<(*it)->getDate() <<endl;
                    if(typeid(**it)==typeid(Tag)){
                        Tag* t = static_cast<Tag*> (*it);
                        f<<"nom : " <<t->getN()<<endl;
                    }

                    
                }
            }

        }


        void afficher(string o){
            ifstream f;
            string line;
            f.open(o +".txt");
            
            while(getline(f,line)){
                if(line.find("id : ")==0){
                    int id =  stoi(line.substr(5));
                    cout << (*searchN(id))->getDesc()<<endl;
                }


                

            }
        }
            
};


inline void TD8(){
     NoteManager nm;
 
    // --- ajouter notes et tags ---
    nm.ajouterN(new Note(1, "Reunion A", "Discussion budget Q3", "2024-01-10"));
    nm.ajouterN(new Note(2, "Reunion A", "Validation roadmap",   "2024-01-10"));
    nm.ajouterN(new Note(3, "Reunion B", "Point equipe",         "2024-01-15"));
    nm.ajouterT(new Tag (4, "Reunion A", "Action item pour Ali", "2024-01-10", "Ali"));
    nm.ajouterT(new Tag (5, "Reunion B", "Suivi par Sara",       "2024-01-15", "Sara"));
 
    // --- test unicite ---
    cout << "\n--- Test unicite ---" << endl;
    nm.ajouterN(new Note(1, "X", "doublon", "2024-01-01"));
    nm.ajouterT(new Tag (4, "X", "doublon tag", "2024-01-01", "Bob"));
    nm.ajouterT(new Tag(1, "X", "cross doublon", "2024-01-01", "Bob")); 
 
    // --- sauvegarder ---
    cout << "\n--- Sauvegarde ---" << endl;
    nm.sauvegarder("Reunion A");
    nm.sauvegarder("Reunion B");
 
    // --- afficher descriptions depuis fichier ---
    cout << "\n--- Descriptions Reunion A ---" << endl;
    nm.afficher("Reunion A");
 
    cout << "\n--- Descriptions Reunion B ---" << endl;
    nm.afficher("Reunion B");

};






#endif // TD8_H
