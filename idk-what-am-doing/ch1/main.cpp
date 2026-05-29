#include <iostream>
#include "Rectangle.h"

using namespace std;


void rect_class_demo() {
    Rectangle rect1(5.0, 3.0); // Create a rectangle with height 5.0 and width 3.0
    cout << "Height: " << rect1.getHauteur() << endl; // Output: 5.0
    cout << "Width: " << rect1.getLargeur() << endl; // Output: 3.0
    cout << "Surface Area: " << rect1.getSurface() << endl; // Output: 15.0

    Rectangle rect2; // Create a rectangle with default constructor
    cout << "Height of rect2: " << rect2.getHauteur() << endl; // Output: 0
    cout << "Width of rect2: " << rect2.getLargeur() << endl; // Output: 0
    cout << "Surface Area of rect2: " << rect2.getSurface() << endl; // Output: 0
}

int main() {
   
    rect_class_demo();
    return 0;
}
