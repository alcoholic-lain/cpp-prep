#include <iostream>
#include <string>

using namespace std;

class Shape{
    private:
        string name;
    public:
        
        string getName(){
            return name;    
        }
    protected:
        void setName(string n){
            name = n;
        }
};

class Circle : public Shape {
    public:

        void getCircleName() {
            //cout << "Circle: " << name << endl;
            cout <<"getCircleName is public, so we can call it but it uses a private feild from its mother class and that's not allowed" << endl;
        }
        void setCircleName(string n){
            setName(n);
        }

};



void shape_demo() {
    Circle c1;
    
    //c1.setName("Circle 1");
    cout << "setName is protected, so we cannot call it directly on c1" << endl;
    c1.setCircleName("Circle 1");
    //cout << c1.name << endl;
    cout <<"name is private, so we cannot access it directly on c1" << endl;
    
    
    c1.getCircleName();

    cout <<"" << endl;



    cout << "getName is public, so we can call it directly on c1" << endl;
    cout << "Shape name: " << c1.getName() << endl; 
    
    Shape c2;
    //c2.setName("Shape 1");
    cout << "Shape name: " << c2.getName() << endl;
    
    
    
    // Output: Shape 1
};




int main() {
   
    shape_demo();
    return 0;
}
