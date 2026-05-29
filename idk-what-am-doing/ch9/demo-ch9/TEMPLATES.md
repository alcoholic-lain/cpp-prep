# Templates Demo - Generic Programming Syntax Guide

This demo demonstrates **function templates** and **class templates** for writing generic, reusable code.

## Function Templates

### Declaring a Function Template

```cpp
template <typename T>
T minimum(T a, T b) {
    return (a < b) ? a : b;
}
```

- `template <typename T>` — Declares T as a generic type placeholder
- `T` — Replaced with actual type when function is called
- Function works with any type that supports `<` operator

### Using Function Templates

```cpp
cout << minimum(3, 7) << endl;        // T = int,    returns 3
cout << minimum(2.5, 1.1) << endl;    // T = double, returns 1.1
cout << minimum('a', 'c') << endl;    // T = char,   returns 'a'
```

The compiler creates a separate version of `minimum()` for each type used.

## Class Templates

### Declaring a Class Template

```cpp
template<typename U, typename V>
class IDK {
    private:
        U x;
        V y;
    
    public:
        // Getters
        U getX() const { return x; }
        V getY() { return y; }
        
        // Setters
        void setX(U a) { x = a; }
        void setY(V b) { y = b; }
        
        // Constructors
        IDK() : x(U()), y(V()) {}
        IDK(U a, V b) : x(a), y(b) {}
        
        // Assignment operator
        IDK& operator=(IDK& o) {
            x = o.x;
            y = o.y;
            return *this;
        }
        
        // Display method
        void disp() {
            cout << "x : " << x << endl;
            cout << "y : " << y << endl;
        }
};
```

- `template<typename U, typename V>` — Declares two generic types
- `U` and `V` — Can be different types
- Class can have multiple template parameters

### Creating Template Class Instances

#### Without explicit type parameters (compiler deduces types)
```cpp
IDK k1(23, 24);        // Compiler deduces: IDK<int, int>
IDK k0('a', "hello");  // Compiler deduces: IDK<char, string>
```

#### With explicit type parameters
```cpp
IDK<int, char> k2;     // Explicitly specify types
```

#### Copy constructor
```cpp
IDK k3(k2);  // Copy k2 into k3
```

## Using Non-Template Classes in Templates

Custom classes can be used as template types:

```cpp
class Cat {
    string meow;
    int age;
    
    public:
        Cat() : age(1), meow("zzz") {}
        Cat(string m, int a) : meow(m), age(a) {}
        
        friend ostream& operator<<(ostream &out, Cat& c) {
            return out << c.meow << "," << "am " << c.age << " yo" << endl;
        }
};

// Using Cat in a template class
IDK k4(42, c1);  // IDK<int, Cat>
k4.disp();       // Calls operator<< on Cat automatically
```

## Template Default Initialization

```cpp
IDK() : x(U()), y(V()) {}
```

- `U()` — Default-constructs an object of type U
- For primitives (int, double): initializes to 0 or 0.0
- For classes: calls default constructor

## Template Method Example

```cpp
void test_temp() {
    // Function templates
    cout << "minimum(3,7) = " << minimum(3, 7) << endl;
    cout << "minimum(2.5,1.1) = " << minimum(2.5, 1.1) << endl;
    
    // Class templates - deduced types
    IDK k1(23, 24);           // IDK<int, int>
    IDK k0('a', "hello");     // IDK<char, string>
    
    // Class templates - explicit types
    IDK<int, char> k2;        // IDK<int, char>
    IDK k3(k2);               // Copy
    
    // Using custom class in template
    Cat c1("mrrr", 3);
    cout << c1 << endl;
    
    IDK k4(42, c1);           // IDK<int, Cat>
    k4.disp();
}
```

## Key Concepts

| Concept | Description |
|---------|-------------|
| **template<typename T>** | Declares a generic type parameter |
| **T** | Placeholder replaced with actual type at compile-time |
| **Specialization** | Compiler creates a new version for each type combination |
| **Deduction** | Compiler can infer types from arguments |
| **Explicit types** | `IDK<int, double>` specifies types directly |

## Advantages of Templates

- **Code reuse** — Write once, works with any type
- **Type safety** — Compile-time checking for each type
- **Performance** — Zero runtime overhead (compile-time generation)
- **Flexibility** — Same algorithm for int, double, custom classes, etc.

## Important Notes

- **Templates are resolved at compile-time** — One version per type combination
- **Compiler needs full definition** in header files (no separate compilation)
- **Type must support required operations** (e.g., `<` operator for minimum)
- **Multiple template parameters** can be different types
- **Can mix template and non-template** types in same class
- **Default constructors** called with `T()` syntax
- **Friend functions** work with templates for operator overloading
