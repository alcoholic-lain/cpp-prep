# Inheritance Demo - Class Hierarchy Syntax Guide

This demo demonstrates **single inheritance** where derived classes inherit from base classes.

## Base Class

The base class defines common attributes and methods:

```cpp
class Employe {
    private:
        string nom, prenom;
        float salaireBase;
    
    public:
        // Default constructor
        Employe() : nom(""), prenom(""), salaireBase(0) {}
        
        // Parametric constructor
        Employe(string n, string p, float s) 
            : nom(n), prenom(p), salaireBase(s) {}
        
        // Destructor
        ~Employe() { 
            cout << "~Employe (" << nom << ")\n"; 
        }
        
        // Getters
        string getNom()     { return nom; }
        string getPrenom()  { return prenom; }
        float  getSalaire() { return salaireBase; }
        
        // Input method
        void saisir() {
            cout << "Nom : ";    cin >> nom;
            cout << "Prenom : "; cin >> prenom;
            salaireBase = 0;
            while (salaireBase <= 0) {
                cout << "Salaire : ";
                cin >> salaireBase;
            }
        }
        
        // Display method
        void afficher() {
            cout << "Nom     : " << nom         << "\n"
                 << "Prenom  : " << prenom      << "\n"
                 << "Salaire : " << salaireBase  << "\n";
        }
};
```

## Derived Class (Inheritance)

The derived class inherits from the base class and adds new functionality:

```cpp
class Ouvrier : public Employe {
    private:
        int heuresSupp;  // Additional attribute specific to Ouvrier
    
    public:
        // Default constructor
        Ouvrier() : heuresSupp(0) {}
        
        // Parametric constructor - call base constructor
        Ouvrier(string n, string p, float s, int h) 
            : Employe(n, p, s), heuresSupp(h) {}
        
        // Destructor
        ~Ouvrier() { 
            cout << "~Ouvrier (" << getNom() << ")\n"; 
        }
        
        // Override saisir - add Ouvrier-specific input
        void saisir() {
            Employe::saisir();  // Call base class method
            cout << "Heures sup : ";
            cin >> heuresSupp;
        }
        
        // Override afficher - add Ouvrier-specific display
        void afficher() {
            Employe::afficher();  // Call base class method
            cout << "Heures sup : " << heuresSupp << "\n";
        }
};
```

## Inheritance Syntax

### Class Declaration
```cpp
class Ouvrier : public Employe {
    // ...
};
```

- `Ouvrier` = derived class (child)
- `Employe` = base class (parent)
- `public` = inheritance type (methods remain public in derived class)

### Constructor Chaining

Initialization list passes data to base constructor:

```cpp
Ouvrier(string n, string p, float s, int h) 
    : Employe(n, p, s),     // Call base constructor
      heuresSupp(h) {}       // Initialize own members
```

### Calling Base Class Methods

Use `BaseClass::method()` to call parent implementation:

```cpp
void saisir() {
    Employe::saisir();       // Call parent's saisir
    // Then add child-specific code
    cin >> heuresSupp;
}
```

## Using Derived Classes

```cpp
int main() {
    // Create objects
    Employe e1("Lain", "Iwakura", 2000);
    Employe e2;
    e2.saisir();
    
    Ouvrier o1;
    o1.saisir();
    
    // Display
    cout << "\n--- Employe (parametric) ---\n"; 
    e1.afficher();
    
    cout << "\n--- Employe (saisie) ---\n";     
    e2.afficher();
    
    cout << "\n--- Ouvrier (saisie) ---\n";     
    o1.afficher();
}
```

## Access Control

- **public** — Accessible everywhere
- **private** — Only accessible in same class (derived classes cannot access)
- **protected** — Accessible in derived classes (not shown in this demo)

## Destructor Order

Destructors are called in **reverse order of construction**:

```
Object created: Ouvrier o1;
    ↓ Ouvrier constructor runs
        ↓ Employe constructor runs

Object destroyed: ~o1;
    ↓ Ouvrier destructor runs
        ↓ Employe destructor runs (automatically called)
```

Output:
```
~Ouvrier (Lain)
~Employe (Lain)
```

## Key Concepts

| Concept | Description |
|---------|-------------|
| **Derived class** | Inherits all members from base class |
| **Constructor chain** | Derived constructor calls base constructor |
| **Method override** | Derived class provides its own implementation |
| **Base::method()** | Call parent's version of overridden method |
| **is-a relationship** | Ouvrier *is-a* Employe |

## Important Notes

- **Inheritance enables code reuse** — Ouvrier doesn't repeat Employe code
- **Access inherited members** using getters (getNom, getPrenom, getSalaire)
- **Private members** cannot be accessed directly in derived class
- **Destructors chain automatically** — base destructor always called
- **Parametric constructor must initialize base** using member initializer list
