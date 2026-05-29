# Operator Overloading - Redefining Built-in Operators

This guide explains how to overload/redefine operators for custom classes in C++.

## What is Operator Overloading?

Operator overloading allows you to define custom behavior for operators (`+`, `=`, `==`, `[]`, etc.) when used with your classes.

```cpp
Tableau t1, t2, t3;
t3 = t1 + t2;  // Uses overloaded + and = operators
```

## Operator Function Syntax

```cpp
return_type operator@(parameters) {
    // Implementation
}
```

- `operator@` — Replace `@` with the operator: `+`, `=`, `==`, `[]`, etc.
- `parameters` — Arguments needed for the operation
- `return_type` — What the operation returns

## Common Operators to Overload

### 1. Assignment Operator `=`

```cpp
Tableau& operator=(Tableau& o) {
    if (this == &o) return *this;  // Guard against self-assignment
    
    // Free old memory
    delete[] tab;
    
    // Copy data
    max = o.getMax();
    remp = o.getRemp();
    tab = new T[max];
    
    for(int i = 0; i < max; ++i) {
        tab[i] = o.tab[i];
    }
    
    return *this;  // Return reference for chaining
}
```

**Usage:**
```cpp
Tableau t1(5), t2(5);
t1 = t2;        // Calls operator=
t1 = t2 = t3;   // Chaining (right-associative)
```

**Key points:**
- Check `this == &o` to avoid self-assignment
- Always return `*this` for chaining
- Return type is `ClassName&` (reference)

### 2. Addition Operator `+`

```cpp
Tableau operator+(Tableau& o) {  // Return by value
    Tableau res(max + o.getMax());  // Create result
    
    for(int i = 0; i < res.getMax(); ++i) {
        if (i < this->max) {
            res[i] = tab[i];  // Copy from this
        } else {
            res[i] = o[i - this->max];  // Copy from o (with offset)
        }
    }
    
    return res;  // Return the result
}
```

**Usage:**
```cpp
Tableau t1(5), t2(3);
Tableau t3 = t1 + t2;  // Concatenates both arrays
```

**Key points:**
- Return by **value** (not reference) — we return a local object
- Combines data from both operands
- `this->max` refers to left operand, `o.getMax()` is right operand

### 3. Equality Operator `==`

```cpp
bool operator==(Tableau& o) {
    if(remp != o.remp) return false;        // Different sizes
    if(max != o.max) return false;
    
    for(int i = 0; i < remp; i++) {
        if(tab[i] != o.tab[i]) {            // Compare elements
            return false;
        }
    }
    return true;
}
```

**Usage:**
```cpp
Tableau t1(5), t2(5);
if(t1 == t2) {
    cout << "Equal" << endl;
}
```

**Key points:**
- Returns `bool` (true/false)
- Compare all relevant members
- Short-circuit: return false on first difference

### 4. Subscript Operator `[]`

```cpp
T& operator[](int a) {
    if(a >= 0 && a < max) {
        return tab[a];  // Return reference to element
    }
    throw out_of_range("indice non existant");  // Error if out of bounds
}
```

**Usage:**
```cpp
Tableau<int> t(5);
t[0] = 10;        // Assignment
cout << t[2];     // Access
```

**Key points:**
- Returns reference `T&` (allows modification)
- Enables array-like syntax
- Throws exception if index out of bounds

### 5. Increment/Decrement Operators

#### Prefix `++obj`
```cpp
Tableau& operator++() {
    // Modify this object
    remp++;
    return *this;  // Return reference
}
```

#### Postfix `obj++`
```cpp
Tableau operator++(int) {  // int parameter distinguishes postfix
    Tableau temp = *this;   // Save old value
    remp++;                 // Increment
    return temp;            // Return old value (by value)
}
```

## Stream Operators

### Output Operator `<<` (friend function)

```cpp
friend ostream& operator<<(ostream &out, Cat& c) {
    out << c.meow << "," << "am " << c.age << " yo" << endl;
    return out;  // Return stream for chaining
}
```

**Usage:**
```cpp
Cat c("meow", 3);
cout << c << endl;  // Calls operator<<
```

**Key points:**
- Usually a **friend function** (access to private members)
- Takes `ostream&` and object reference
- Returns `ostream&` for chaining: `cout << a << b << c;`

### Input Operator `>>` (friend function)

```cpp
friend istream& operator>>(istream &in, Cat& c) {
    in >> c.meow >> c.age;
    return in;
}
```

## Member Functions vs Friend Functions

### Member Function Operators

```cpp
Tableau& operator=(const Tableau& o) {  // This is implied first parameter
    // ...
}
```

- Called as `t1 = t2;` (t1 is implicit `this`)
- Access to private members
- Most operators should be members

### Friend Function Operators

```cpp
friend Tableau operator+(const Tableau& a, const Tableau& b) {
    // No implicit this parameter
    // ...
}
```

- Called as `t1 + t2;` (both are explicit parameters)
- Access to private members (friend privilege)
- Use for stream operators (`<<`, `>>`)

## Operator Overloading Rules

| Operator | Member/Friend | Returns | Notes |
|----------|---------------|---------|-------|
| `=` | Member | `Type&` | Must check self-assignment |
| `+`, `-`, `*` | Member | `Type` | Return by value |
| `==`, `!=`, `<` | Member | `bool` | Comparison operators |
| `[]` | Member | `Type&` | Array-like access |
| `++`, `--` | Member | `Type&` (prefix), `Type` (postfix) | Postfix has `int` param |
| `<<`, `>>` | Friend | `ostream&`, `istream&` | Stream operators |
| `()` | Member | Varies | Function call operator |

## Important Notes

- **Self-assignment check** — Always test `this != &other` in assignment
- **Return by value or reference?** — Return reference for assignment/modification operators, value for creation operators
- **Chain-ability** — Assignment returns `*this` to enable `a = b = c;`
- **Const correctness** — Use `const` for parameters that shouldn't be modified
- **Operator precedence** — Cannot change precedence or arity (number of operands)
- **Friend functions** — Necessary for stream operators and some binary operators
- **Exception handling** — Use exceptions for invalid operations (e.g., out of bounds `[]`)

## Common Mistakes

```cpp
// ❌ WRONG: Return by value in assignment (can't chain)
Tableau operator=(Tableau& o) { return *this; }

// ✅ CORRECT: Return by reference
Tableau& operator=(Tableau& o) { return *this; }

// ❌ WRONG: Forget self-assignment check
Tableau& operator=(Tableau& o) {
    delete[] tab;  // Oops! Deleted what we need to copy
    // ...
}

// ✅ CORRECT: Check first
Tableau& operator=(Tableau& o) {
    if (this == &o) return *this;
    delete[] tab;
    // ...
}
```

---

## Generic Operator Overloading Template

Here's a comprehensive generic class that demonstrates overloading multiple operators:

```cpp
class Complex {
    private:
        double real, imag;
    
    public:
        // Constructor
        Complex(double r = 0, double i = 0) : real(r), imag(i) {}
        
        // ==================== ARITHMETIC OPERATORS ====================
        
        // Addition operator (binary, member function)
        Complex operator+(const Complex& other) const {
            return Complex(real + other.real, imag + other.imag);
        }
        
        // Subtraction operator (binary, member function)
        Complex operator-(const Complex& other) const {
            return Complex(real - other.real, imag - other.imag);
        }
        
        // Multiplication operator (binary, member function)
        Complex operator*(const Complex& other) const {
            double r = real * other.real - imag * other.imag;
            double i = real * other.imag + imag * other.real;
            return Complex(r, i);
        }
        
        // ==================== COMPARISON OPERATORS ====================
        
        // Equality operator
        bool operator==(const Complex& other) const {
            return (real == other.real) && (imag == other.imag);
        }
        
        // Inequality operator
        bool operator!=(const Complex& other) const {
            return !(*this == other);
        }
        
        // ==================== ASSIGNMENT OPERATORS ====================
        
        // Assignment operator
        Complex& operator=(const Complex& other) {
            if (this != &other) {
                real = other.real;
                imag = other.imag;
            }
            return *this;
        }
        
        // Add-assign operator (+=)
        Complex& operator+=(const Complex& other) {
            real += other.real;
            imag += other.imag;
            return *this;
        }
        
        // ==================== UNARY OPERATORS ====================
        
        // Unary negation operator (-)
        Complex operator-() const {
            return Complex(-real, -imag);
        }
        
        // Prefix increment (++x)
        Complex& operator++() {
            real++;
            imag++;
            return *this;
        }
        
        // Postfix increment (x++)
        Complex operator++(int) {
            Complex temp = *this;
            ++(*this);
            return temp;
        }
        
        // ==================== SUBSCRIPT OPERATOR ====================
        
        // Subscript operator [] - access component by index
        double& operator[](int index) {
            if (index == 0) return real;
            if (index == 1) return imag;
            throw out_of_range("Complex index out of range");
        }
        
        // ==================== FUNCTION CALL OPERATOR ====================
        
        // Function call operator () - allows object to behave like a function
        double operator()(int power) const {
            if (power == 0) return 1;
            if (power == 1) return sqrt(real*real + imag*imag);  // magnitude
            return -1;  // undefined for other powers
        }
        
        // ==================== STREAM OPERATORS (friend) ====================
        
        // Output stream operator
        friend ostream& operator<<(ostream& out, const Complex& c) {
            out << c.real;
            if (c.imag >= 0) out << "+";
            out << c.imag << "i";
            return out;
        }
        
        // Input stream operator
        friend istream& operator>>(istream& in, Complex& c) {
            in >> c.real >> c.imag;
            return in;
        }
};

// Usage
int main() {
    Complex c1(3, 4), c2(1, 2);
    
    // Arithmetic
    Complex c3 = c1 + c2;        // operator+
    Complex c4 = c1 * c2;        // operator*
    
    // Comparison
    if (c1 == c2) { }             // operator==
    if (c1 != c2) { }             // operator!=
    
    // Assignment
    c1 = c2;                      // operator=
    c1 += c2;                     // operator+=
    
    // Unary
    Complex c5 = -c1;             // operator-
    ++c1;                         // operator++() prefix
    c1++;                         // operator++(int) postfix
    
    // Subscript
    c1[0] = 5;                    // operator[] (read/write)
    
    // Function call
    double mag = c1(1);           // operator() - magnitude
    
    // Stream
    cout << c1 << endl;           // operator<<
    cin >> c2;                    // operator>>
    
    return 0;
}
```

### Key Syntax Patterns

| Operator Type | Syntax | Return Type | Notes |
|---------------|--------|-------------|-------|
| **Binary (member)** | `Type operator@(const Type& o) const` | `Type` | Return by value for new objects |
| **Assignment** | `Type& operator=(const Type& o)` | `Type&` | Return reference for chaining |
| **Unary prefix** | `Type& operator++()` | `Type&` | Return reference to this |
| **Unary postfix** | `Type operator++(int)` | `Type` | `int` param distinguishes postfix |
| **Subscript** | `Type& operator[](int i)` | `Type&` | Return reference for modification |
| **Function call** | `Type operator()(params...)` | `Type` | Makes object callable |
| **Stream (friend)** | `friend ostream& operator<<(ostream&, const Type&)` | `ostream&` | Allow chaining, access private |
