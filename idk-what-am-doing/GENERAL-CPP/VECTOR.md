# Vector Demo - STL Vector Syntax Guide

This demo shows fundamental operations on C++ `std::vector` including indexed access, searching, insertion, modification, and deletion.

## Creating a Vector

```cpp
vector<int> tab;  // Empty vector of integers
```

## Adding Elements

### Push Back (add to end)
```cpp
tab.push_back(1);  // Adds 1 to end
tab.push_back(2);  // Vector: {1, 2, 3}
tab.push_back(3);
```

## Accessing Elements

### Using Iterators
```cpp
cout << *tab.begin() << endl;  // First element using iterator
```

### Using Index Operator []
```cpp
cout << tab[1] << endl;  // Access element at index 1 (value: 2)
```

### Using at() Method (bounds checking)
```cpp
cout << tab.at(2) << endl;  // Access element at index 2 (value: 3)
                            // Throws exception if out of bounds
```

## Searching for an Element

```cpp
vector<int>::iterator search(vector<int> &tab, int x) {
    for(vector<int>::iterator it = tab.begin(); it != tab.end(); ++it) {
        if(*it == x) {
            return it;  // Found - return iterator
        }
    }
    return tab.end();  // Not found
}

// Usage
vector<int>::iterator res = search(tab, 2);
cout << *res << endl;  // Dereference to get value
```

## Getting Position (Index)

Vectors allow pointer arithmetic - subtract iterators to get distance:

```cpp
vector<int>::iterator res = search(tab, 2);
cout << res - tab.begin() << endl;  // Position of element (0-based index)
```

## Inserting Elements

`insert()` adds at the specified position and shifts elements:

```cpp
tab.insert(tab.begin(), 0);           // Insert 0 at beginning
tab.insert(tab.begin() + 2, 67);      // Insert 67 at index 2
```

## Modifying Elements

### Using Index
```cpp
tab[1] = 69;  // Change element at index 1
```

### Using Iterator
```cpp
*(tab.end() - 1) = 23;  // Change last element
```

## Removing Elements

### Remove Last Element
```cpp
tab.pop_back();  // Removes last element
```

### Remove by Iterator
```cpp
tab.erase(search(tab, 67));  // Remove element with value 67
tab.erase(tab.begin() + 1);   // Remove at index 1
tab.erase(tab.end() - 1);     // Remove last element
```

## Displaying Vector

```cpp
void showtab(vector<int> &tab) {
    for(vector<int>::iterator it = tab.begin(); it != tab.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
}
```

## Iterators & Arithmetic

Vectors support **random access iterators** - you can use arithmetic:

```cpp
it + 2           // Move iterator forward 2 positions
tab.begin() + 5  // Iterator to element at index 5
tab.end() - 1    // Iterator to last element
res - tab.begin() // Distance between iterators (index)
```

## Key Vector Methods Used

| Method | Purpose |
|--------|---------|
| `push_back(x)` | Add to end |
| `begin()` | Iterator to first element |
| `end()` | Iterator past last element |
| `operator[]` | Direct index access |
| `at(i)` | Safe indexed access with bounds check |
| `insert(it, x)` | Insert at position |
| `erase(it)` | Remove element |
| `pop_back()` | Remove last element |

## Important Notes

- **Vectors are dynamic arrays** with O(1) random access using `[]` or `at()`
- **Insert/erase in middle are slow** (O(n)) because elements must shift
- **Iterators allow arithmetic** (unlike lists) — you can do `it + 5`
- **Insert/erase invalidate iterators** to elements at/after the operation
- **tab.end()** points past the last valid element (not dereferenceable)
