#include "TD9.h"
#include <iostream>
using namespace std;



/*
Exercice 1 : Fonctions génériques
On veut définir les fonctions suivantes en tant que fonctions génériques :
1. La fonction « myMax » qui retourne le maximum entre deux valeurs du même type.
2. La fonction « comp_type » qui permet de comparer deux valeurs ayant le même type
et qui affiche un message dans le cas où ces valeurs sont identiques.
3. La fonction « calculerSomme » qui retourne la somme entre deux opérandes du
même type.
4. Modifier la fonction « calculerSomme » pour qu’elle puisse faire la somme de deux
opérandes du type différents.
5. La fonction « moyenne » permettant de calculer et de retourner la moyenne des
éléments d’un tableau d’un type donné
*/
template <typename T> 
T myMax(T a ,T b){
    return (a>b)? a : b;
}

//Each function needs its own template<> line:
template <typename T>
void comp_type(T a , T b){
    try{
        if (a==b){
            throw string("sont identique");
        }else
        {
            cout << a << " et "<< b <<" dif"<<endl;
        }   

    }
    catch (string msg){
        cout << msg <<endl;
    }
};


template<typename U>
U calculerSomme(U a, U b){
    return (a + b) ;
}




template<typename T>

T moyenne(T *tab , int size){
    T m = T();
    for(int i = 0 ; i<size;++i ){
        m += tab[i];
    }
    return (size !=0)? m/size : m ;
}


void EX1(){

    comp_type("string","hi");
    comp_type(1.0,1.1);
    comp_type(1,2);
    comp_type(3,3);


    int size1=5;
    float *tab1 = new float[size1];
    for (int i = 0 ; i <  size1 ; ++i){
        tab1[i]=i;
    }

    int size2=5;
    int *tab2 = new int[size2];
    for (int i = 0 ; i <  size2 ; ++i){
        tab2[i]=i+2;
    }


    cout<<"moy tab1 : "<< moyenne(tab1,size1)<<endl;
    cout<<"moy tab2 : "<< moyenne(tab2,size2)<<endl;

    cout << "calculsomme(6,7) : "<<calculerSomme(6,7)<<endl;
    cout << "calculsomme(\"hello\", \" there\") : "<<calculerSomme(string("hello"),string(" there"))<<endl;

    

}











/*
Exercice 2 : Classe générique
Définir une classe générique (template) Rectangle, dont les côtés du rectangle sont du même
type donné.
Cette classe offre un constructeur paramétré et une méthode « hauteur() » qui retourne la
valeur de l’hauteur relatif au rectangle.
*/
template <typename T >
class Rectangle{
    private:
        T h, l;
    public:
        Rectangle(T a ,T b){l= a;h=b;}
        T hauteur(){return h;}
};

void EX2(){
    Rectangle r1(2,5);
    cout<<"hauteur de r1"<<r1.hauteur()<<endl;

};


/*
Exercice 3 : Classe générique
Implémenter la classe template Tableau qui permet de modéliser un tableau dynamique dont
le type des éléments est générique.
Cette classe est caractérisée par un tableau dynamique donc le type des éléments est
générique, le nombre de cases disponibles (taille) dans le tableau ainsi que le nombre de cases
remplies.
La classe Tableau offre les opérations suivantes :
- Un constructeur paramétré qui prend en paramètre la taille maximale du tableau.
- Un destructeur
- Un constructeur de copie
- La surcharge de l’opérateur=
- La surcharge de l’opérateur+
- La surcharge de l’opérateur==
- La surcharge de l’opérateur[]
- Une méthode ajouter_fin qui permet d’ajouter à la fin une valeur dans le tableau et de mettre à jour la taille du tableau.
- Une méthode « supprimer » qui prend en paramètre l’indice. Elle permet de supprimer
l’élément i et mettre à jours la taille du tableau.
*/

template<typename T>
class Tableau{
    T *tab;
    int max,remp;
    public:
    int getMax(){return max;}
    int getRemp(){return remp;}
    Tableau(int m){tab = new T[m]();remp=0;max=m;}
    Tableau(){tab=nullptr;max = 0;remp=0;}
    Tableau(Tableau& o){max=o.getMax();remp=o.getRemp();tab = new T[max] ; for(int i =0;i<max;++i){tab[i]=o.tab[i];}}
    Tableau& operator=(Tableau& o){
        if (this == &o) return *this;   // self-assignment guard
        max=o.getMax();remp=o.getRemp();
        delete[] tab;
        tab = new T[max] ; 
        for(int i =0;i<max;++i){tab[i]=o.tab[i];}
        return *this;
    }
    ~Tableau(){delete[] tab;}

    Tableau operator+(Tableau& o){        // return by value, not ref to local
       Tableau res(max+o.getMax());
       for(int i =0;i<res.getMax();++i){
            if (i<this->max){
                res[i]=tab[i];
            }else{
                res[i]=o[i - this->max];  // offset into o's own indices
            }
        }
        return res;

    }
    bool operator==(Tableau& o){
        if(remp!=o.remp){return false;}
        if(max!=o.max){return false;}
        for(int i=0;i<remp;i++){
            if(tab[i]!=o.tab[i]){return false;}
        }
        return true;

    }

    T& operator[](int a){
    if(a >= 0 && a < max){ return tab[a]; }
    throw out_of_range("indice non existant");
}
    void ajouter_fin(const T &o){
        if (remp==max){
            
            T *temp = new T[max+1];
            for (int i=0;i<max;++i){
                temp[i]=tab[i];
            }
            delete[] tab;
            tab=temp;
            tab[max]=o;
            max++;
            remp++;

        }else{
            tab[remp]=o;
            remp++;
            
        }

    }
    void supprimer(int a){
        if (a < 0 || a >= max) {
            cout << "Erreur: indice " << a << " hors bornes [0," << max-1 << "]";
            return;
        }
        for (int i=a+1 ; i<max;++i){
            tab[i-1]=tab[i];
        }
        remp--;
        max--;
    }
    void afficher(){
        cout << "{ ";
        for (int i = 0 ; i<max;++i){
            cout << tab[i] ;
            if (i!=max-1){
                cout << " , ";
            }
        }
        cout << " }"<<endl;
    }



    
};



















// ════════════════════════════════════════════════════════════════════════════
//  EX3 – tests complets
// ════════════════════════════════════════════════════════════════════════════
void EX3() {
    cout << "\n====== EX3 : Tests Tableau<T> ======\n";
 
    // ── 1. Constructeur paramétré + ajouter_fin ──────────────────────────────
    cout << "\n[1] Constructeur + ajouter_fin\n";
    Tableau<int> t1(3);
    t1.ajouter_fin(10);
    t1.ajouter_fin(20);
    t1.ajouter_fin(30);
    cout << "t1 (3 elements) : "; t1.afficher();
 
    // ── 2. ajouter_fin au-delà de la capacité initiale (redimensionnement) ───
    cout << "\n[2] ajouter_fin au-dela de la capacite initiale\n";
    t1.ajouter_fin(40);   // force resize
    cout << "t1 apres ajout de 40 (max=" << t1.getMax()
         << ", remp=" << t1.getRemp() << ") : ";
    t1.afficher();
 
    // ── 3. Constructeur de copie ─────────────────────────────────────────────
    cout << "\n[3] Constructeur de copie\n";
    Tableau<int> t2(t1);
    cout << "t2 copie de t1 : "; t2.afficher();
    t2.ajouter_fin(99);
    cout << "t2 apres ajout 99 : "; t2.afficher();
    cout << "t1 inchange      : "; t1.afficher();
 
    // ── 4. operator= ────────────────────────────────────────────────────────
    cout << "\n[4] operator=\n";
    Tableau<int> t3(1);
    t3 = t1;
    cout << "t3 = t1 : "; t3.afficher();
    // auto-affectation
    t3 = t3;
    cout << "t3 = t3 (auto-affectation, doit rester identique) : "; t3.afficher();
 
    // ── 5. operator+ ────────────────────────────────────────────────────────
    cout << "\n[5] operator+\n";
    Tableau<int> a(2), b(2);
    a.ajouter_fin(1); a.ajouter_fin(2);
    b.ajouter_fin(3); b.ajouter_fin(4);
    Tableau<int> c = a + b;
    cout << "a       : "; a.afficher();
    cout << "b       : "; b.afficher();
    cout << "a + b   : "; c.afficher();
 
    // ── 6. operator== ───────────────────────────────────────────────────────
    cout << "\n[6] operator==\n";
    Tableau<int> x(2), y(2), z(2);
    x.ajouter_fin(5); x.ajouter_fin(6);
    y.ajouter_fin(5); y.ajouter_fin(6);
    z.ajouter_fin(5); z.ajouter_fin(9);
    cout << "x : "; x.afficher();
    cout << "y : "; y.afficher();
    cout << "z : "; z.afficher();
    cout << "x == y ? " << (x == y ? "true" : "false") << " (attendu: true)\n";
    cout << "x == z ? " << (x == z ? "true" : "false") << " (attendu: false)\n";
 
    // ── 7. operator[] ────────────────────────────────────────────────────────
    cout << "\n[7] operator[]\n";
    cout << "t1[0]=" << t1[0] << "  t1[1]=" << t1[1] << "  t1[2]=" << t1[2] << "\n";
    t1[0] = 100;
    cout << "t1[0] = 100 => "; t1.afficher();
    // indice hors bornes
    try {
        int v = t1[999];
        (void)v;
    } catch (const out_of_range& e) {
        cout << "t1[999] : exception capturee : " << e.what() << "\n";
    }
 
    // ── 8. supprimer ────────────────────────────────────────────────────────
    cout << "\n[8] supprimer\n";
    Tableau<int> s(5);
    s.ajouter_fin(1); s.ajouter_fin(2); s.ajouter_fin(3);
    s.ajouter_fin(4); s.ajouter_fin(5);
    cout << "s avant suppression   : "; s.afficher();
    s.supprimer(0);   // supprimer le premier
    cout << "apres supprimer(0)    : "; s.afficher();
    s.supprimer(s.getRemp() - 1); // supprimer le dernier
    cout << "apres supprimer(fin)  : "; s.afficher();
    s.supprimer(1);   // supprimer au milieu
    cout << "apres supprimer(1)    : "; s.afficher();
    s.supprimer(99);  // indice invalide
    cout << "supprimer(99) : doit afficher un message d'erreur\n";
 
    // ── 9. Type générique : Tableau<double> ──────────────────────────────────
    cout << "\n[9] Type generique : Tableau<double>\n";
    Tableau<double> td(3);
    td.ajouter_fin(1.1); td.ajouter_fin(2.2); td.ajouter_fin(3.3);
    cout << "td<double> : "; td.afficher();
 
    // ── 10. Type générique : Tableau<string> ─────────────────────────────────
    cout << "\n[10] Type generique : Tableau<string>\n";
    Tableau<string> ts(2);
    ts.ajouter_fin(string("hello"));
    ts.ajouter_fin(string("world"));
    cout << "ts<string> : "; ts.afficher();
    Tableau<string> ts2 = ts;
    ts2.ajouter_fin(string("!"));
    cout << "ts2 apres ajout '!' : "; ts2.afficher();
    cout << "ts inchange         : "; ts.afficher();
 
    cout << "\n====== Fin EX3 ======\n";
}


void TD9() {
    cout << "TD9 function is running" << std::endl;
    EX1();
    EX2();
    EX3();
};


//A non-const lvalue reference means: "give me a reference to an existing named variable in memory that I might modify."
// void ajouter_fin(T &o) use const !!