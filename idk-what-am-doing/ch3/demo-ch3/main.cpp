#include <iostream>




using namespace std;

// to do :
/*     
implementez entierement la classe Tableau qui gere un tableau dynamique d'entiers.

Attributs prives : int* m_data, int m_taille.

Methodes obligatoires :
- Constructeur parametre : Tableau(int taille) — alloue et initialise a 0
- Destructeur : libere la memoire
- Constructeur de copie : copie profonde
- Operateur d'affectation : copie profonde avec test auto-affectation
- void set(int i, int val) et int get(int i) 
Dans main(), demontrez que la copie est profonde : modifiez le tableau original apres copie et verifiez que la copie est inchangee.
*/





class Tableau {
    private:
        int* m_data;
        int m_taille;
    public:
        Tableau(int taille) : m_taille(taille) {
            m_data = new int[m_taille]();
        }
        ~Tableau() {
            delete[] m_data;
        }
        Tableau(const Tableau& other) : m_taille(other.m_taille) {
            m_data = new int[m_taille];
            for (int i = 0; i < m_taille; ++i) {
                m_data[i] = other.m_data[i];
            }
        }
        Tableau& operator=(Tableau& other) {
            if (this != &other) {
                delete[] m_data;
                m_taille = other.m_taille;
                m_data = new int[m_taille];
                for (int i = 0; i < m_taille; ++i) {
                    m_data[i] = other.m_data[i];
                }
            }
            return *this;
        }
        void set(int i, int val) {
            if (i >= 0 && i < m_taille) {
                m_data[i] = val;
            }
        }
        int get(int i)  {
            
            if (i >= 0 && i < m_taille) {
                return m_data[i];
            }
            return -1; // or throw an exception
        }
        void afficher() {
            
            for (int i = 0; i < m_taille; ++i) {
                cout << m_data[i] << " ";
            }
            cout << endl;
        }
};

void demo_copy_op(){
    Tableau t1(5);
    t1.set(0, 10);
    t1.set(1, 20);
    Tableau t2(t1); // Copy constructor
    t2.set(0, 30);
    
    Tableau t3(5);
    t3 = t1; // Copy assignment operator
    t3.set(1, 40);

    cout << "t1: "; 
    t1.afficher();
    cout << "t2: "; 
    t2.afficher();
    cout << "t3: "; 
    t3.afficher();
}










int main() {
   demo_copy_op();

    
    return 0;
};
