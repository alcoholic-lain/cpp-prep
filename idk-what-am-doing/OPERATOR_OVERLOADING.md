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
