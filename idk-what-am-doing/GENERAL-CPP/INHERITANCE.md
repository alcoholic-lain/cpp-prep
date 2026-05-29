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

---

## Generic Inheritance Template

Here's a generalized single inheritance example:

```cpp
// ==================== BASE CLASS ====================
class Animal {
    protected:
        string name;
        int age;
    
    public:
        // Constructors
        Animal() : name(""), age(0) {}
        Animal(string n, int a) : name(n), age(a) {}
        
        // Destructor
        ~Animal() {
            cout << "~Animal destructor (" << name << ")\n";
        }
        
        // Getters
        string getName() const { return name; }
        int getAge() const { return age; }
        
        // Setters
        void setName(string n) { name = n; }
        void setAge(int a) { age = a; }
        
        // Virtual method
        virtual void speak() const {
            cout << name << " makes a sound\n";
        }
        
        // Non-virtual method (not meant to be overridden)
        void sleep() const {
            cout << name << " is sleeping\n";
        }
};

// ==================== DERIVED CLASS ====================
class Dog : public Animal {
    private:
        double weight;  // Dog-specific attribute
    
    public:
        // Default constructor
        Dog() : weight(0) {}
        
        // Parametric constructor
        Dog(string n, int a, double w) 
            : Animal(n, a), weight(w) {}
        
        // Destructor
        ~Dog() {
            cout << "~Dog destructor (" << name << ")\n";
        }
        
        // Dog-specific getter/setter
        double getWeight() const { return weight; }
        void setWeight(double w) { weight = w; }
        
        // Override parent's speak()
        void speak() const override {
            cout << name << " barks: Woof Woof!\n";
        }
        
        // Dog-specific method
        void fetch(string object) const {
            cout << name << " fetches the " << object << "\n";
        }
};

class Cat : public Animal {
    private:
        int lives;
    
    public:
        Cat() : lives(9) {}
        Cat(string n, int a, int l) : Animal(n, a), lives(l) {}
        
        ~Cat() {
            cout << "~Cat destructor (" << name << ")\n";
        }
        
        int getLives() const { return lives; }
        
        void speak() const override {
            cout << name << " meows: Meow!\n";
        }
        
        void hunt() const {
            cout << name << " is hunting mice\n";
        }
};

// ==================== USAGE ====================

int main() {
    // Create derived objects
    Dog dog("Buddy", 5, 25.5);
    Cat cat("Whiskers", 3, 9);
    
    // Use base class methods
    cout << dog.getName() << " is " << dog.getAge() << " years old\n";
    dog.sleep();
    
    // Use overridden method (polymorphic behavior)
    dog.speak();
    cat.speak();
    
    // Use derived-specific methods
    dog.fetch("ball");
    cat.hunt();
    
    // Create as base class pointers (true polymorphism)
    Animal* animal1 = new Dog("Rex", 7, 30);
    Animal* animal2 = new Cat("Mittens", 2, 9);
    
    animal1->speak();  // Calls Dog::speak()
    animal2->speak();  // Calls Cat::speak()
    
    // Cleanup (destructors chain)
    delete animal1;    // ~Dog, then ~Animal
    delete animal2;    // ~Cat, then ~Animal
    
    return 0;
}
```

**Output:**
```
Buddy is 5 years old
Buddy is sleeping
Buddy barks: Woof Woof!
Whiskers meows: Meow!
Buddy fetches the ball
Whiskers is hunting mice
Rex barks: Woof Woof!
Mittens meows: Meow!
~Dog destructor (Rex)
~Animal destructor (Rex)
~Cat destructor (Mittens)
~Animal destructor (Mittens)
```

### Inheritance Syntax Checklist

- ✅ Base class has constructor(s)
- ✅ Base class has destructor
- ✅ Derived class inherits: `class Derived : public Base {}`
- ✅ Derived constructor calls base: `Derived(...) : Base(...) {}`
- ✅ Override base methods: `void method() override {}`
- ✅ Call base implementation: `Base::method()`
- ✅ Chain constructors and destructors properly
- ✅ Destructors are automatic — no need to call explicitly
