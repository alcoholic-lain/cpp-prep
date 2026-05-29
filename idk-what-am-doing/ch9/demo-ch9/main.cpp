#include <iostream>
#include "TD9.h"

using namespace std;


template <typename T> 
/*
Declares a template with a generic type T. 
T is a placeholder that the compiler replaces with an actual type 
(int, double, etc.) 
when the function is called.
*/

//Fonctions Générique :
T minimum (T a,T b ){
    return (a<b)?  a :  b ;
};

/*
T (return type) — the function returns a value of the same type as its arguments.
minimum — the function name.
T a, T b — two parameters, both of type T.
*/




//Classes Générique


class Cat{
    string meow;
    int age;
    public :
    string getM(){return meow;}
    int getA(){return age;}
    void setM(string m ){meow=m;}
    void setA(int a){age=a;}

    Cat(){age=1;meow="zzz";}
    Cat(string m, int a){meow =m;age=a;}

    friend ostream& operator<< (ostream &out,Cat& c){ 
        return out<<c.meow<<","<<"am "<<c.age<<" yo"<<endl;
    };

    
};




template<typename U , typename V>


class IDK{
    private:
        U x;
        V y;
    public:
        U getX()const {return x;}
        V getY(){return y;}
        void setX(U a){x=a;}
        void setY(V b){y=b;}

        IDK(){x=U();y=V();}
        IDK(U a, V b){x=a;y=b;}
        IDK& operator=(IDK& o){x=o.x;y=o.y; return *this;}
        void disp(){
            cout<<"x : " << x <<endl;
            cout<<"y : " << y <<endl;
        }
};


void test_temp(){
    cout << "demo-ch9 is running" << endl;  
    cout <<"minimum(3,7) = " << minimum(3, 7)<<endl;                // T = int,    returns 3
    cout <<"minimum(2.5,1.1) = " << minimum(2.5,1.1) <<endl;        // T = double, returns 1.1
    cout <<"minimum('a','b') = " << minimum('a','c') <<endl;        // T = char,   returns 'a'
    cout <<"#####################################"<<endl;
    IDK k1(23,24);
    IDK k0('a',"hello");
    // prob : 
    IDK<int,char> k2;
    IDK k3(k2) ;
    cout << "#####################################" << endl;
    Cat c1("mrrr", 3);
    cout << c1 << endl;
    Cat c2;
    cout << c2 <<endl;

    IDK k4(42, c1);             //Cat used as a template type
    k4.disp();                  // calls operator<< on Cat automatically
}












int main() {
    //test_temp();    

    TD9();
    return 0;
}
