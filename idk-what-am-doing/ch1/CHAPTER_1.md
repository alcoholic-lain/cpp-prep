# Chapter 1 - Object-Oriented Programming Basics

This chapter introduces the fundamentals of OOP: classes, objects, constructors, destructors, getters, and setters.

## Class Definition

A class is a blueprint for creating objects:

```cpp
class Rectangle {
    private:
        double hauteur;
        double largeur;
    
    public:
        // Constructors
        Rectangle(double h, double l) {
            this->hauteur = h;
            this->largeur = l;
        }
        
        Rectangle() {
            this->hauteur = 0;
            this->largeur = 0;
        }
        
        // Destructor
        ~Rectangle() {
            cout << "Rectangle object is being destroyed" << endl;
        }
        
        // Getters
        double getHauteur() {
            return hauteur;
        }
        
        double getLargeur() {
            return largeur;
        }
        
        double getSurface() {
            return hauteur * largeur;
        }
        
        // Setters
        void setHauteur(double h) {
            hauteur = h;
        }
        
        void setLargeur(double l) {
            largeur = l;
        }
};
```

## Key Components

### Private Members
```cpp
private:
    double hauteur;
    double largeur;
```

- Can only be accessed inside the class
- Protects internal data from external modification
- Enforces access through getters/setters

### Public Members
```cpp
public:
    double getHauteur() { return hauteur; }
```

- Accessible from outside the class
- Methods (functions) that provide controlled access
- Part of the class interface

## Constructors

Constructors initialize objects when they're created.

### Parametric Constructor

```cpp
Rectangle(double h, double l) {
    this->hauteur = h;
    this->largeur = l;
}
```

- **Called with arguments:** `Rectangle rect1(5.0, 3.0);`
- Sets initial values based on parameters
- `this->` refers to current object's member

### Default Constructor

```cpp
Rectangle() {
    this->hauteur = 0;
    this->largeur = 0;
}
```

- **Called without arguments:** `Rectangle rect2;`
- Initializes all members to default values
- Used when object is created without parameters

**Usage:**
```cpp
Rectangle rect1(5.0, 3.0);  // Calls parametric constructor
Rectangle rect2;             // Calls default constructor
```

## Destructor

A destructor cleans up when an object is destroyed:

```cpp
~Rectangle() {
    cout << "Rectangle object is being destroyed" << endl;
}
```

- Declared with `~` prefix and same name as class
- Called automatically when object goes out of scope
- Used for cleaning up resources (closing files, freeing memory, etc.)
- Cannot take parameters or return values

## Getters

Getters provide read-only access to private members:

```cpp
double getHauteur() {
    return hauteur;
}

double getLargeur() {
    return largeur;
}

double getSurface() {
    return hauteur * largeur;
}
```

- Read private data safely
- Can include calculations (like `getSurface()`)
- Convention: prefix with `get` + member name

**Usage:**
```cpp
Rectangle rect1(5.0, 3.0);
cout << "Height: " << rect1.getHauteur() << endl;    // Output: 5.0
cout << "Width: " << rect1.getLargeur() << endl;     // Output: 3.0
cout << "Area: " << rect1.getSurface() << endl;      // Output: 15.0
```

## Setters

Setters modify private members safely:

```cpp
void setHauteur(double h) {
    hauteur = h;
}

void setLargeur(double l) {
    largeur = l;
}
```

- Allow controlled modification of private data
- Can include validation
- Convention: prefix with `set` + member name

**Usage:**
```cpp
Rectangle rect1(5.0, 3.0);
rect1.setHauteur(10.0);  // Change height to 10.0
rect1.setLargeur(4.0);   // Change width to 4.0
```

## Object Creation and Lifecycle

```cpp
int main() {
    Rectangle rect1(5.0, 3.0);     // Constructor called
    cout << "Area: " << rect1.getSurface() << endl;  // 15.0
    
    Rectangle rect2;               // Default constructor called
    cout << "Area: " << rect2.getSurface() << endl;  // 0.0
    
    return 0;
    // Destructors called for rect1 and rect2 as they go out of scope
}
```

**Output:**
```
Area: 15.0
Area: 0.0
Rectangle object is being destroyed
Rectangle object is being destroyed
```

## Encapsulation Benefits

| Aspect | Benefit |
|--------|---------|
| **Private data** | Prevents accidental modification |
| **Getters** | Controlled read-only access |
| **Setters** | Validation before changes |
| **Constructors** | Ensures proper initialization |
| **Destructors** | Automatic cleanup |

## The `this` Pointer

`this` is a special pointer to the current object:

```cpp
Rectangle(double h, double l) {
    this->hauteur = h;  // Set this object's hauteur
    this->largeur = l;  // Set this object's largeur
}
```

- Used to distinguish object members from parameters
- Implicit in most cases (can omit `this->`)
- Useful when parameter names match member names

## Key Concepts

| Concept | Purpose |
|---------|---------|
| **Class** | Blueprint for objects |
| **Private** | Restrict access to data |
| **Public** | Define interface |
| **Constructor** | Initialize object |
| **Destructor** | Clean up object |
| **Getter** | Read data safely |
| **Setter** | Modify data safely |

## Important Notes

- **Every object calls constructor** when created
- **Every object calls destructor** when destroyed
- **Getters return copies** (or references) - modifying return value doesn't affect object
- **Setters control modification** — add validation if needed
- **Private by default is safer** — only expose what's needed
- **Constructor can be overloaded** — multiple versions with different parameters
