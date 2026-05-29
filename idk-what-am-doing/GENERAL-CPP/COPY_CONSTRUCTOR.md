# Copy Constructor & Assignment Operator - Deep Copy Demo

This demo demonstrates **copy constructors** and **assignment operators** for implementing deep copying of dynamic memory.

## The Problem: Shallow vs Deep Copy

By default, C++ makes **shallow copies** where objects share the same memory. This is dangerous with dynamic allocation:

```cpp
// Shallow copy - both point to same memory
Tableau t1(5);
Tableau t2 = t1;  // t2.m_data points to SAME array as t1.m_data
t2.m_data[0] = 999;  // Also modifies t1!
```

## Solution: Deep Copy

```cpp
class Tableau {
    private:
        int* m_data;
        int m_taille;
    public:
        // Constructor
        Tableau(int taille) : m_taille(taille) {
            m_data = new int[m_taille]();  // Allocate and initialize to 0
        }
        
        // Destructor - free memory
        ~Tableau() {
            delete[] m_data;
        }
};
```

## Copy Constructor - Initialize from Another Object

The copy constructor creates a **new independent copy** of an object:

```cpp
Tableau(const Tableau& other) : m_taille(other.m_taille) {
    m_data = new int[m_taille];  // Allocate NEW memory
    for (int i = 0; i < m_taille; ++i) {
        m_data[i] = other.m_data[i];  // Copy values
    }
}

// Usage
Tableau t1(5);
t1.set(0, 10);
Tableau t2(t1);  // Copy constructor called
t2.set(0, 30);   // Only t2 affected, t1 unchanged
```

## Assignment Operator - Assign One Object to Another

The assignment operator copies one object into an existing object:

```cpp
Tableau& operator=(Tableau& other) {
    // 1. Check for self-assignment (this != &other)
    if (this != &other) {
        // 2. Free old memory
        delete[] m_data;
        
        // 3. Copy size
        m_taille = other.m_taille;
        
        // 4. Allocate new memory
        m_data = new int[m_taille];
        
        // 5. Copy values
        for (int i = 0; i < m_taille; ++i) {
            m_data[i] = other.m_data[i];
        }
    }
    // 6. Return reference to self
    return *this;
}

// Usage
Tableau t1(5);
t1.set(0, 10);
Tableau t3(5);
t3 = t1;        // Assignment operator called
t3.set(1, 40);  // Only t3 affected, t1 unchanged
```

## Getter/Setter Methods

```cpp
void set(int i, int val) {
    if (i >= 0 && i < m_taille) {
        m_data[i] = val;
    }
}

int get(int i) {
    if (i >= 0 && i < m_taille) {
        return m_data[i];
    }
    return -1;  // Error value
}

void afficher() {
    for (int i = 0; i < m_taille; ++i) {
        cout << m_data[i] << " ";
    }
    cout << endl;
}
```

## Verification of Deep Copy

```cpp
void demo_copy_op() {
    Tableau t1(5);
    t1.set(0, 10);
    t1.set(1, 20);
    
    // Test copy constructor
    Tableau t2(t1);
    t2.set(0, 30);  // Change t2
    
    // Test assignment operator
    Tableau t3(5);
    t3 = t1;
    t3.set(1, 40);  // Change t3
    
    cout << "t1: "; t1.afficher();  // 10 20 0 0 0
    cout << "t2: "; t2.afficher();  // 30 20 0 0 0
    cout << "t3: "; t3.afficher();  // 10 40 0 0 0
}
```

**Output shows each object maintains its own data independently.**

## Key Differences

| Feature | Copy Constructor | Assignment Operator |
|---------|------------------|---------------------|
| When called | `Tableau t2(t1);` | `t3 = t1;` |
| Target state | Object being created | Object already exists |
| Memory cleanup | No old memory to free | Must delete[] old memory |
| Self-check | Not needed | Must check `this != &other` |
| Return type | (void - initializer) | `Tableau&` |

## Critical Rules

1. **Always delete[] old memory** in assignment before allocating new
2. **Check for self-assignment** to avoid deleting data you need to copy
3. **Allocate NEW memory** - don't share pointers
4. **Copy all data** element by element for arrays
5. **Return *this** from assignment operator for chaining

## Important Notes

- **Without these, default shallow copy** is used which causes memory issues
- **Both constructors and operators** must be implemented for safe classes
- **Deep copy** means each object owns independent copies of dynamic data
- **Destructors** ensure memory is properly freed when objects are destroyed
