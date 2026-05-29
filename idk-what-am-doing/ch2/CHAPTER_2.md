# Chapter 2 - Encapsulation and Access Control

This chapter covers access levels (public, private, protected) and how inheritance interacts with these access levels.

## Access Control Levels

### Private

```cpp
class Shape {
    private:
        string name;  // Only accessible inside Shape class
    
    public:
        string getName() {
            return name;  // Can access private member here
        }
};
```

- **Accessible only inside the class**
- Not accessible to derived classes
- Not accessible outside the class
- Strongest protection

### Protected

```cpp
class Shape {
    protected:
        void setName(string n) {  // Accessible in derived classes
            name = n;
        }
    
    private:
        string name;
};
```

- **Accessible inside the class AND derived classes**
- NOT accessible outside the class
- Allows controlled access in subclasses

### Public

```cpp
class Shape {
    public:
        string getName() {
            return name;
        }
};

Shape s;
s.getName();  // Can call from outside
```

- **Accessible everywhere** (inside class, derived classes, outside)
- Weakest protection
- Part of the class interface

## Access Control in Inheritance

### Example Setup

```cpp
class Shape {
    private:
        string name;  // Private - NOT accessible to Circle
    
    protected:
        void setName(string n) {  // Protected - accessible to Circle
            name = n;
        }
    
    public:
        string getName() {  // Public - accessible everywhere
            return name;
        }
};

class Circle : public Shape {
    public:
        void setCircleName(string n) {
            setName(n);  // ✅ Can call protected parent method
            // name = "test";  // ❌ Cannot access private parent member
        }
        
        void getCircleName() {
            cout << getName() << endl;  // ✅ Can call public parent method
        }
};
```

## Access Visibility Table

| Member Type | Same Class | Derived Class | Outside Class |
|-------------|-----------|---------------|---------------|
| **private** | ✅ YES | ❌ NO | ❌ NO |
| **protected** | ✅ YES | ✅ YES | ❌ NO |
| **public** | ✅ YES | ✅ YES | ✅ YES |

## Practical Example

```cpp
class Shape {
    private:
        string name;  // Internal storage
    
    protected:
        void setName(string n) {  // Helper for derived classes
            name = n;
        }
    
    public:
        string getName() {  // Public interface
            return name;
        }
};

class Circle : public Shape {
    public:
        // This method is public, so it can be called outside
        void setCircleName(string n) {
            // ✅ Can call protected setName here
            setName(n);
        }
};

int main() {
    Circle c1;
    
    // ✅ Public method - can call from outside
    c1.setCircleName("Circle 1");
    
    // ✅ Public method - can call from outside
    cout << c1.getName() << endl;
    
    // ❌ Protected method - CANNOT call from outside
    // c1.setName("test");  // ERROR
    
    // ❌ Private member - CANNOT access from outside
    // cout << c1.name << endl;  // ERROR
    
    return 0;
}
```

## Inheritance Access Modes

When inheriting, you can specify how parent members are inherited:

```cpp
class Circle : public Shape {   // Public inheritance
    // Public members stay public
    // Protected members stay protected
};

class Circle : protected Shape { // Protected inheritance
    // Public members become protected
    // Protected members stay protected
};

class Circle : private Shape {   // Private inheritance
    // All members become private
};
```

**Most common:** `public` inheritance (IS-A relationship)

## Why This Hierarchy?

### Private = Implementation
```cpp
private:
    string name;  // Internal data - nobody needs to know about this
```

- Hide internal implementation details
- Prevent direct access that could corrupt state

### Protected = Extension
```cpp
protected:
    void setName(string n) {}  // Helper for derived classes
```

- Provide tools for subclasses
- Still hidden from external code

### Public = Interface
```cpp
public:
    string getName() {}  // What external code needs
```

- Define what users of the class can do
- Hide how it works internally

## Encapsulation Principle

**Hide what you can, protect what you must, expose what you need to.**

```cpp
class BankAccount {
    private:
        double balance;  // Hide implementation
    
    protected:
        void validateAmount(double amt) {  // Helper for derived classes
            if (amt < 0) throw exception();
        }
    
    public:
        void withdraw(double amt) {  // Public interface
            validateAmount(amt);
            balance -= amt;
        }
        
        double getBalance() {
            return balance;
        }
};
```

Users don't need to know about `validateAmount`, and they can't directly modify `balance`.

## Common Mistakes

```cpp
// ❌ WRONG: Exposing internal implementation
class Shape {
    public:
        string name;  // Anyone can modify directly
};

// ✅ CORRECT: Hide internals
class Shape {
    private:
        string name;
    public:
        void setName(string n) { name = n; }
        string getName() { return name; }
};

// ❌ WRONG: Can't access parent protected in derived
class Circle : public Shape {
    void test() {
        // cout << name;  // ERROR - private in Shape
    }
};

// ✅ CORRECT: Use protected methods
class Circle : public Shape {
    void test() {
        setName("test");  // ✅ Works - protected method
    }
};
```

## Key Concepts

| Concept | Purpose |
|---------|---------|
| **private** | Hide implementation details |
| **protected** | Share tools with derived classes |
| **public** | Define public interface |
| **Encapsulation** | Bundle data and methods, control access |
| **Inheritance** | Respect parent's access rules |

## Important Notes

- **Default access is private** — Specify public/protected explicitly
- **Private members are inherited** — But not accessible in derived class
- **Protected provides IS-A relationship** — Derived classes can extend functionality
- **Always use strictest access** — Default to private, elevate only when needed
- **Getters for reading** — Safe because they return by value or const reference
- **Setters for writing** — Can include validation and error checking
