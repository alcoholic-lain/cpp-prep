#include <iostream>
#include <string>

using namespace std;


void const_demo() {
    const int x = 10; // x is a constant integer
    cout << "Value of x: " << x << endl; // Output: 10

    // x = 20; // This will cause a compilation error because x is constant
    // cout << "Value of x after modification: " << x << endl; // This line will not be executed
}

void getline_demo() {
    string s1,s2,s3;
    cout << "demo function called" << endl;
    cout << "Enter a string: ";
    getline(cin, s1);
    cout << "s1: " << s1 << endl;
    cout << "Enter another string: ";
    cin >> s2; // This will read only up to the first whitespace    
    cout << "s2: " << s2 << endl;
    s3 = s1 + " " + s2;
    cout << "Concatenated string: " << s3 << endl;  
}

void ref_demo(){
    string s1 = "Hello";
    string &ref = s1; // ref is a reference to s1
    cout << "s1: " << s1 << endl; // Output: Hello
    cout << "ref: " << ref << endl; // Output: Hello

    ref = "World"; // Modifying ref will modify s1
    cout << "s1 after modification: " << s1 << endl; // Output: World
    cout << "ref after modification: " << ref << endl; // Output: World
}


void pointer_demo() {
    string s1 = "Hello";
    string *ptr = &s1; // ptr is a pointer to s1
    cout << "s1: " << s1 << endl; // Output: Hello
    cout << "*ptr: " << *ptr << endl; // Output: Hello

    *ptr = "World"; // Modifying the value pointed to by ptr will modify s1
    cout << "s1 after modification: " << s1 << endl; // Output: World
    cout << "*ptr after modification: " << *ptr << endl; // Output: World
}

void permut_ref(int & a,int & b){
    int temp = a;
    a = b;
    b = temp;
}
void permut_ptr(int *a,int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
void permut_copy(int a,int b){
    int temp = a;
    a = b;
    b = temp;
}

void passage_par_ref_demo(){
    int x = 5, y = 10;
    cout << "Before permutation: x = " << x << ", y = " << y << endl; // Output: x = 5, y = 10
    permut_ref(x, y);
    cout << "After permutation: x = " << x << ", y = " << y << endl; // Output: x = 10, y = 5
}

void passage_par_ptr_demo(){
    int x = 5, y = 10;
    cout << "Before permutation: x = " << x << ", y = " << y << endl; // Output: x = 5, y = 10
    permut_ptr(&x, &y);
    cout << "After permutation: x = " << x << ", y = " << y << endl; // Output: x = 10, y = 5
}

void passage_par_copy_demo(){
    int x = 5, y = 10;
    cout << "Before permutation: x = " << x << ", y = " << y << endl; // Output: x = 5, y = 10
    permut_copy(x, y);
    cout << "After permutation: x = " << x << ", y = " << y << endl; // Output: x = 5, y = 10 (no change)
    // Note: The values of x and y remain unchanged because permut_copy works with copies of the arguments
}





int main() {
    getline_demo();
    ref_demo();
    pointer_demo();
    passage_par_ref_demo();
    passage_par_ptr_demo();
    passage_par_copy_demo();    
    return 0;
}
