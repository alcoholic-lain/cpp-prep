# Chapter 6 - Polymorphism

Polymorphism allows objects of different types to be treated through a common interface. The primary mechanism is **method overriding** in derived classes.

*Note: See [FILE_IO_POLYMORPHISM.md](../ch8/demo-ch8/FILE_IO_POLYMORPHISM.md) for a practical example with RTTI and file I/O.*

## What is Polymorphism?

**Polymorphism** = "many forms"

One interface can represent different underlying forms (data types). When you call a method on a base class pointer/reference, the correct derived class version is called.

```cpp
Compte* compte1 = new CompteCourant(123, 1000);
Compte* compte2 = new CompteEpargne(456, 5000);

compte1->afficher();    // Calls CompteCourant::afficher()
compte2->afficher();    // Calls CompteEpargne::afficher()
```

## Virtual Functions - The Key

Without `virtual`, the function called is determined at **compile-time** (static).  
With `virtual`, the function called is determined at **runtime** based on the actual object type (dynamic).

### Without Virtual (Static Binding)

```cpp
class Compte {
    public:
        void afficher() {
            cout << "Generic account\n";
        }
};

class CompteCourant : public Compte {
    public:
        void afficher() {
            cout << "Compte Courant (Checking Account)\n";
        }
};

Compte* compte = new CompteCourant();
compte->afficher();  // Output: "Generic account" ❌ Wrong!
```

The compiler sees `Compte*` so it calls `Compte::afficher()`.

### With Virtual (Dynamic Binding)

```cpp
class Compte {
    protected:
        long RIB;
        double solde;
    
    public:
        Compte(long rib, double sol) : RIB(rib), solde(sol) {}
        
        virtual void afficher() const {
            cout << "Compte - RIB: " << RIB << ", Solde: " << solde << "\n";
        }
        
        virtual ~Compte() {}  // Virtual destructor!
};

class CompteCourant : public Compte {
    private:
        double decouvertAutorise;
    
    public:
        CompteCourant(long rib, double sol, double dec) 
            : Compte(rib, sol), decouvertAutorise(dec) {}
        
        void afficher() const override {
            Compte::afficher();
            cout << "Type: Compte Courant\n";
            cout << "Decouvert Autorise: " << decouvertAutorise << "\n";
        }
};

class CompteEpargne : public Compte {
    private:
        double tauxInteret;
    
    public:
        CompteEpargne(long rib, double sol, double taux) 
            : Compte(rib, sol), tauxInteret(taux) {}
        
        void afficher() const override {
            Compte::afficher();
            cout << "Type: Compte Epargne\n";
            cout << "Taux Interet: " << tauxInteret << "%\n";
        }
};

// Usage
Compte* compte = new CompteCourant(123, 1000, 500);
compte->afficher();  // Output: Calls CompteCourant::afficher() ✅ Correct!
```

The program looks at what `compte` *actually points to* and calls the right `afficher()`.

## Using Polymorphism in Containers

Store base class pointers and use them polymorphically:

```cpp
class Banque {
    private:
        vector<Compte*> tab;  // Store base class pointers
    
    public:
        bool ajouter(Compte const &C) {
            Compte *p = new Compte(C);
            tab.push_back(p);
            return true;
        }
        
        bool ajouter(CompteCourant const &C) {
            Compte *p = new CompteCourant(C);
            tab.push_back(p);
            return true;
        }
        
        bool ajouter(CompteEpargne const &C) {
            Compte *p = new CompteEpargne(C);
            tab.push_back(p);
            return true;
        }
        
        void afficher() {
            for(vector<Compte*>::iterator i = tab.begin(); i != tab.end(); i++) {
                (*i)->afficher();  // Calls correct derived version
            }
        }
};

// Usage
Banque banque;
banque.ajouter(CompteCourant(100, 5000, 1000));
banque.ajouter(CompteEpargne(200, 10000, 2.5));
banque.afficher();  // Each account displays itself correctly
```

## Virtual Destructors

Always make destructors virtual in polymorphic classes:

```cpp
class Compte {
    public:
        // WITHOUT virtual:
        // Compte* compte = new CompteCourant();
        // delete compte;  // ❌ Only Compte::~Compte() called
        //                 // CompteCourant::~CompteCourant() SKIPPED!
        //                 // Memory leak!
        
        // WITH virtual:
        virtual ~Compte() {
            cout << "~Compte destructor\n";
        }
};

class CompteCourant : public Compte {
    private:
        double decouvertAutorise;
    
    public:
        ~CompteCourant() override {
            cout << "~CompteCourant destructor\n";
        }
};

// Usage
Compte* compte = new CompteCourant(123, 1000, 500);
delete compte;  
// Output:
// ~CompteCourant destructor  ✓ Called first
// ~Compte destructor         ✓ Called second (proper cleanup)
```

Without `virtual`, only the base destructor runs, leaving derived class resources uncleaned.

## Pure Virtual Functions (Abstract Classes)

A pure virtual function has no implementation and forces derived classes to provide one:

```cpp
class Compte {
    public:
        virtual void afficher() const = 0;  // Pure virtual - no implementation
        virtual double calculerInteret() = 0;
        virtual ~Compte() {}
};

class CompteCourant : public Compte {
    public:
        void afficher() const override {
            cout << "Compte Courant\n";
        }
        
        double calculerInteret() override {
            return solde * 0.01;  // Simple interest calculation
        }
};

class CompteEpargne : public Compte {
    public:
        void afficher() const override {
            cout << "Compte Epargne\n";
        }
        
        double calculerInteret() override {
            return solde * 0.03;  // Higher interest for savings
        }
};

// Compte c;  // ❌ ERROR: Cannot instantiate abstract class
CompteCourant cc(100, 5000, 1000);  // ✅ OK: Concrete class with implementations
```

A class with pure virtual functions is **abstract** — it cannot be instantiated, only inherited from.

## Method Overriding Rules

1. **Same method name**
2. **Same parameter types and count**
3. **Same return type** (or covariant)
4. **Mark with `override`** in derived class (C++11+)
5. **Base class method should be `virtual`**

```cpp
class Compte {
    public:
        virtual void afficher() const {
            cout << "Base Compte\n";
        }
};

class CompteCourant : public Compte {
    public:
        void afficher() const override {  // Correct override
            cout << "Compte Courant\n";
        }
};

// Usage
const Compte* compte = new CompteCourant(123, 1000, 500);
compte->afficher();  // ✓ Works - const object, const method

// Non-const object:
Compte* compte2 = new CompteCourant(456, 2000, 1000);
compte2->afficher();  // ✓ Works - const method can be called on non-const
```

**Key point:** `const` objects can only call `const` methods.

## Runtime Type Identification (RTTI)

Use `typeid()` and `dynamic_cast` to work with actual types:

```cpp
Compte* compte = new CompteCourant(123, 5000, 1000);

// Check actual type
if (typeid(*compte) == typeid(CompteCourant)) {
    cout << "It's a Checking Account!\n";
}

// Cast and use specific methods
CompteCourant* cc = dynamic_cast<CompteCourant*>(compte);
if (cc != nullptr) {
    double decouvert = cc->getDecouvertAutorise();  // Method only in CompteCourant
}
```

See [FILE_IO_POLYMORPHISM.md](../ch8/demo-ch8/FILE_IO_POLYMORPHISM.md) for a complete example with RTTI.

## Polymorphism Benefits

| Benefit | Example |
|---------|---------|
| **Code reuse** | Write once for base, works for all derived |
| **Flexibility** | Add new types without changing existing code |
| **Maintainability** | Centralized interface in base class |
| **Scalability** | Easy to add new derived classes |

## Polymorphism Drawbacks

- **Slight performance cost** — Virtual function lookup overhead
- **Complexity** — Harder to debug and understand flow
- **Memory overhead** — Virtual function table (vtable) per class

## The Polymorphic Pattern (Bank Example)

```cpp
// 1. Define base class with virtual methods
class Compte {
    protected:
        long RIB;
        double solde;
    
    public:
        Compte(long rib, double sol) : RIB(rib), solde(sol) {}
        virtual ~Compte() {}
        
        virtual void afficher() const {
            cout << "Compte - RIB: " << RIB << ", Solde: " << solde << "\n";
        }
        
        virtual bool retirer(double montant) {
            if (montant <= solde) {
                solde -= montant;
                return true;
            }
            return false;
        }
};

// 2. Implement concrete derived classes
class CompteCourant : public Compte {
    private:
        double decouvertAutorise;
    
    public:
        CompteCourant(long rib, double sol, double dec) 
            : Compte(rib, sol), decouvertAutorise(dec) {}
        
        void afficher() const override {
            Compte::afficher();
            cout << "Type: Compte Courant, Decouvert: " << decouvertAutorise << "\n";
        }
        
        bool retirer(double montant) override {
            if (montant <= solde + decouvertAutorise) {
                solde -= montant;
                return true;
            }
            return false;
        }
};

class CompteEpargne : public Compte {
    private:
        double tauxInteret;
    
    public:
        CompteEpargne(long rib, double sol, double taux) 
            : Compte(rib, sol), tauxInteret(taux) {}
        
        void afficher() const override {
            Compte::afficher();
            cout << "Type: Compte Epargne, Taux: " << tauxInteret << "%\n";
        }
};

// 3. Use through base class pointers (Bank container)
class Banque {
    private:
        vector<Compte*> tab;
    
    public:
        bool ajouter(Compte const &C) {
            Compte *p = new Compte(C);
            tab.push_back(p);
            return true;
        }
        
        bool ajouter(CompteCourant const &C) {
            Compte *p = new CompteCourant(C);
            tab.push_back(p);
            return true;
        }
        
        bool ajouter(CompteEpargne const &C) {
            Compte *p = new CompteEpargne(C);
            tab.push_back(p);
            return true;
        }
        
        void afficher() {
            for(auto it = tab.begin(); it != tab.end(); it++) {
                (*it)->afficher();  // Calls correct derived version
            }
        }
        
        ~Banque() {
            for(auto it = tab.begin(); it != tab.end(); it++) {
                delete *it;  // Virtual destructor ensures proper cleanup
            }
        }
};

// 4. Usage
int main() {
    Banque banque;
    banque.ajouter(CompteCourant(100, 5000, 1000));
    banque.ajouter(CompteEpargne(200, 10000, 2.5));
    
    banque.afficher();  // Each account displays itself correctly
}
```

## Key Concepts

| Concept | Meaning |
|---------|---------|
| **Virtual** | Method resolved at runtime based on actual type |
| **Override** | Derived class provides its own version |
| **Pure virtual** | No implementation - must override in derived |
| **Abstract class** | Contains pure virtual - cannot instantiate |
| **RTTI** | Runtime Type Information - check types at runtime |
| **dynamic_cast** | Safe cast with type checking |

## Important Notes

- **Always declare virtual destructors** in polymorphic base classes
- **Mark overrides with `override`** — helps catch mistakes
- **Use pointers or references** — Polymorphism requires indirection
- **Abstract classes cannot be instantiated** — Only inherited from
- **Virtual has small performance cost** — Usually worth it for flexibility
- **RTTI is slower** — Use only when necessary

---

## Generic Polymorphism Template

Here's a generalized polymorphic hierarchy without specific domain:

```cpp
// ==================== BASE CLASS ====================
class Shape {
    protected:
        string id;
    
    public:
        Shape(string name = "") : id(name) {}
        
        // Virtual methods (can be overridden)
        virtual void display() const {
            cout << "Shape: " << id << "\n";
        }
        
        virtual double area() const = 0;  // Pure virtual
        virtual double perimeter() const = 0;  // Pure virtual
        
        // Virtual destructor (CRITICAL)
        virtual ~Shape() {
            cout << "~Shape destructor\n";
        }
};

// ==================== DERIVED CLASSES ====================

class Circle : public Shape {
    private:
        double radius;
    
    public:
        Circle(string name, double r) : Shape(name), radius(r) {}
        
        ~Circle() override {
            cout << "~Circle destructor\n";
        }
        
        void display() const override {
            cout << "Circle \"" << id << "\" (r=" << radius << ")\n";
        }
        
        double area() const override {
            return M_PI * radius * radius;
        }
        
        double perimeter() const override {
            return 2 * M_PI * radius;
        }
};

class Rectangle : public Shape {
    private:
        double width, height;
    
    public:
        Rectangle(string name, double w, double h) 
            : Shape(name), width(w), height(h) {}
        
        ~Rectangle() override {
            cout << "~Rectangle destructor\n";
        }
        
        void display() const override {
            cout << "Rectangle \"" << id << "\" (" << width << "x" << height << ")\n";
        }
        
        double area() const override {
            return width * height;
        }
        
        double perimeter() const override {
            return 2 * (width + height);
        }
};

class Triangle : public Shape {
    private:
        double a, b, c;  // sides
    
    public:
        Triangle(string name, double side_a, double side_b, double side_c)
            : Shape(name), a(side_a), b(side_b), c(side_c) {}
        
        ~Triangle() override {
            cout << "~Triangle destructor\n";
        }
        
        void display() const override {
            cout << "Triangle \"" << id << "\" (" << a << "," << b << "," << c << ")\n";
        }
        
        double area() const override {
            // Heron's formula
            double s = (a + b + c) / 2;
            return sqrt(s * (s - a) * (s - b) * (s - c));
        }
        
        double perimeter() const override {
            return a + b + c;
        }
};

// ==================== USAGE ====================

int main() {
    // Create polymorphic container
    vector<Shape*> shapes;
    
    // Add different types
    shapes.push_back(new Circle("C1", 5));
    shapes.push_back(new Rectangle("R1", 4, 6));
    shapes.push_back(new Triangle("T1", 3, 4, 5));
    
    // Use polymorphically
    for (Shape* shape : shapes) {
        shape->display();
        cout << "  Area: " << shape->area() << "\n";
        cout << "  Perimeter: " << shape->perimeter() << "\n";
    }
    
    // Cleanup with virtual destructors
    for (Shape* shape : shapes) {
        delete shape;
    }
    
    return 0;
}
```

**Output:**
```
Circle "C1" (r=5)
  Area: 78.5398
  Perimeter: 31.4159
Rectangle "R1" (4x6)
  Area: 24
  Perimeter: 20
Triangle "T1" (3,4,5)
  Area: 6
  Perimeter: 12
~Circle destructor
~Rectangle destructor
~Triangle destructor
~Shape destructor (x3)
```

### Polymorphism Syntax Checklist

- ✅ Base class has `virtual` methods
- ✅ Base class has `virtual ~Destructor()`
- ✅ Pure virtual methods use `= 0`
- ✅ Derived classes override with `override` keyword
- ✅ Use base class pointers/references in containers
- ✅ Call methods on base pointers — correct version executes
- ✅ Destructors chain properly in hierarchy
