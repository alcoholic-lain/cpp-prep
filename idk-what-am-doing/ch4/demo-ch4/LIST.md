# List Demo - STL List Syntax Guide

This demo shows the fundamental operations on C++ `std::list` including creation, insertion, searching, and deletion.

## Creating a List

```cpp
list<int> tab;  // Empty list of integers
```

## Adding Elements

### Push Back (add to end)
```cpp
tab.push_back(1);   // Adds 1 to the end
tab.push_back(2);   // List: {1, 2}
tab.push_back(4);   // List: {1, 2, 4}
```

### Push Front (add to beginning)
```cpp
tab.push_front(0);  // Adds 0 to the front
                    // List: {0, 1, 2, 4}
```

## Iterators

Iterators allow you to traverse and access elements in the list.

### Creating an Iterator
```cpp
list<int>::iterator it = tab.begin();  // Points to first element
```

### Moving Through the List
```cpp
++it;  // Move to next element
```

### Accessing the Element
```cpp
cout << *it;  // Dereference to get value
```

### Bounds Checking
```cpp
it != tab.end()    // Check if reached end
it == tab.begin()  // Check if at beginning
```

## Searching for an Element

```cpp
list<int>::iterator searchlist(list<int> &tab, int x) {
    for(list<int>::iterator it = tab.begin(); it != tab.end(); ++it) {
        if(*it == x) {
            return it;  // Found - return iterator
        }
    }
    return tab.end();  // Not found - return end
}

// Usage
if(searchlist(tab, 4) != tab.end()) {
    cout << "found";
} else {
    cout << "not found";
}
```

## Inserting an Element

`insert()` adds an element **before** the given position.

```cpp
tab.insert(searchlist(tab, 4), 3);
// Inserts 3 before element 4
// If list was {0, 1, 2, 4}, now {0, 1, 2, 3, 4}
```

## Erasing Elements

### Remove a Single Element
```cpp
tab.erase(searchlist(tab, 2));  // Removes element with value 2
```

### Remove All Elements
```cpp
list<int>::iterator it = tab.begin();
while(it != tab.end()) {
    it = tab.erase(it);  // erase() returns iterator to next element
}
```

## Displaying the List

```cpp
void showlist(list<int> &tab) {
    cout << "{";
    if(tab.begin() != tab.end()) {
        for(list<int>::iterator it = tab.begin(); it != tab.end(); ++it) {
            if(it == tab.begin()) {
                cout << *it;
            } else {
                cout << "," << *it;
            }
        }
    } else {
        cout << " ";  // Empty list
    }
    cout << "}" << endl;
}
```

## Important Notes

- **Insertion/Deletion** are inefficient with lists if you need indexed access (unlike vectors)
- **Iterators** are bidirectional; you must find the position manually
- `insert()` inserts **before** the iterator position, not after
- `erase()` returns an iterator to the next element, useful for deletion loops
- `tab.end()` points to one past the last element (not a valid element)

## Key List Methods Used

| Method | Purpose |
|--------|---------|
| `push_back(x)` | Add to end |
| `push_front(x)` | Add to front |
| `begin()` | Iterator to first element |
| `end()` | Iterator past last element |
| `insert(it, x)` | Insert before iterator |
| `erase(it)` | Remove element at iterator |
| `erase(it)` in loop | Returns next iterator |
