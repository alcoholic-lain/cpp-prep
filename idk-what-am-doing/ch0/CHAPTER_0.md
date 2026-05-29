# Chapter 0 - Introduction to C++ Basics

This chapter covers fundamental C++ concepts including constants, strings, references, pointers, and different parameter passing methods.

## Constants

```cpp
const int x = 10;  // Declare a constant
cout << "Value of x: " << x << endl;  // Output: 10

// x = 20;  // ERROR: Cannot modify constant
```

- `const` keyword makes a variable immutable
- Must be initialized at declaration
- Attempting to modify causes compilation error

## String Operations

### String Input with getline()

```cpp
string s1, s2, s3;
cout << "Enter a string: ";
getline(cin, s1);  // Reads entire line including spaces
cout << "s1: " << s1 << endl;

cout << "Enter another string: ";
cin >> s2;  // Reads only up to first whitespace
cout << "s2: " << s2 << endl;

s3 = s1 + " " + s2;  // String concatenation
cout << "Concatenated string: " << s3 << endl;
```

**Key difference:**
- `getline(cin, string)` — Reads entire line (including spaces)
- `cin >> string` — Reads single word (stops at whitespace)

## References

A reference is an alias to an existing variable:

```cpp
string s1 = "Hello";
string &ref = s1;  // ref is a reference to s1

cout << "s1: " << s1 << endl;     // Output: Hello
cout << "ref: " << ref << endl;   // Output: Hello

ref = "World";  // Modifying ref modifies s1
cout << "s1 after: " << s1 << endl;   // Output: World
cout << "ref after: " << ref << endl; // Output: World
```

**Reference characteristics:**
- Cannot be null
- Cannot be reassigned to another variable
- Acts as an alias — changes affect the original
- Declared with `&`

## Pointers

A pointer stores the memory address of a variable:

```cpp
string s1 = "Hello";
string *ptr = &s1;  // ptr points to s1 (& = address-of operator)

cout << "s1: " << s1 << endl;         // Output: Hello
cout << "*ptr: " << *ptr << endl;     // Output: Hello (dereference)

*ptr = "World";  // Modifying pointed value modifies s1
cout << "s1 after: " << s1 << endl;   // Output: World
cout << "*ptr after: " << *ptr << endl; // Output: World
```

**Pointer characteristics:**
- Can be null
- Can point to different variables
- Uses `&` to get address, `*` to dereference
- Must be initialized before use

## Passing Parameters - Three Methods

### 1. Passing by Reference

```cpp
void permut_ref(int &a, int &b) {  // Parameters are references
    int temp = a;
    a = b;
    b = temp;
}

int main() {
    int x = 5, y = 10;
    cout << "Before: x = " << x << ", y = " << y << endl;  // 5, 10
    permut_ref(x, y);
    cout << "After: x = " << x << ", y = " << y << endl;   // 10, 5 ✅ CHANGED
}
```

- Parameters are **references to originals**
- Modifications affect the caller's variables
- Efficient for large objects (no copying)

### 2. Passing by Pointer

```cpp
void permut_ptr(int *a, int *b) {  // Parameters are pointers
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int x = 5, y = 10;
    cout << "Before: x = " << x << ", y = " << y << endl;  // 5, 10
    permut_ptr(&x, &y);  // Pass addresses
    cout << "After: x = " << x << ", y = " << y << endl;   // 10, 5 ✅ CHANGED
}
```

- Parameters are **pointers** (must pass addresses with `&`)
- Modifications affect the caller's variables (through dereference `*`)
- More explicit about intention to modify

### 3. Passing by Value (Copy)

```cpp
void permut_copy(int a, int b) {  // Parameters are copies
    int temp = a;
    a = b;
    b = temp;
}

int main() {
    int x = 5, y = 10;
    cout << "Before: x = " << x << ", y = " << y << endl;  // 5, 10
    permut_copy(x, y);  // Pass values
    cout << "After: x = " << x << ", y = " << y << endl;   // 5, 10 ❌ UNCHANGED
    // Note: Function worked on COPIES, not originals
}
```

- Parameters are **independent copies**
- Modifications do NOT affect caller's variables
- Inefficient for large objects (copying overhead)

## Comparison Table

| Method | Syntax | Modifications Affect Original? | Memory Efficient? |
|--------|--------|--------------------------------|-------------------|
| **By Reference** | `void func(int &a)` | ✅ YES | ✅ YES |
| **By Pointer** | `void func(int *a)` | ✅ YES | ✅ YES |
| **By Value** | `void func(int a)` | ❌ NO | ❌ NO |

## When to Use Each

- **Reference** — Default for modifying parameters (cleaner syntax)
- **Pointer** — When null is possible, or pointer arithmetic needed
- **Value** — For small immutable data, or read-only parameters

## Important Notes

- **References cannot be null** — Always valid
- **Pointers can be null** — Must check before dereferencing
- **References are like const pointers** — Can't change what they reference
- **Use `const` reference** for read-only parameters: `void func(const int &a)`
- **Pass by reference is safer than by pointer** for most cases
