# Map Demo - STL Map Syntax Guide

This demo shows fundamental operations on C++ `std::map` including insertion, access, iteration, and key-value storage.

## Creating a Map

```cpp
map<string, int> mdc;  // Map with string keys and int values
```

## Adding/Accessing Elements

Maps use key-based access with `[]` operator. If key doesn't exist, it's created:

```cpp
mdc["jan"] = 31;   // Insert or update key "jan" with value 31
mdc["feb"] = 28;
mdc["mar"] = 31;
```

### Retrieving Values
```cpp
cout << mdc["feb"] << endl;  // Access value for key "feb" (prints 28)
```

## Iterating Through Map

Maps store elements sorted by key. Use iterators to traverse:

```cpp
for(map<string, int>::iterator it = mdc.begin(); it != mdc.end(); ++it) {
    cout << it->first  << " ";  // Key
    cout << it->second << endl; // Value
}
```

### Iterator Structure
```cpp
it->first   // Access the key
it->second  // Access the value
```

## Displaying a Map

```cpp
void showmap(map<string, int> &m) {
    for(map<string, int>::iterator it = m.begin(); it != m.end(); ++it) {
        cout << "[" << it->first << "," << it->second << "]" << endl;
    }
}
```

## Key Characteristics

- **Automatically sorted by key** — Elements appear in sorted order
- **Key-value pairs** — Each element is a pair of (key, value)
- **Unique keys** — Each key can appear only once
- **Default insertion** — Using `[]` creates key if it doesn't exist

## Key Map Methods Used

| Method | Purpose |
|--------|---------|
| `map[key]` | Insert/access value with key |
| `begin()` | Iterator to first pair (smallest key) |
| `end()` | Iterator past last pair |
| `it->first` | Access key from iterator |
| `it->second` | Access value from iterator |

## Example Output

Starting with empty map:
```
mdc["jan"] = 31
mdc["feb"] = 28
mdc["mar"] = 31
```

After iterating:
```
[feb,28]
[jan,31]
[mar,31]
```

(Sorted alphabetically by key)

```
mdc["apr"] = 30
```

After adding "apr":
```
[apr,30]
[feb,28]
[jan,31]
[mar,31]
```

(Still sorted, new entry inserted in correct position)

## Important Notes

- **Maps are ordered** — keys are automatically sorted in ascending order
- **Access by key** — Use `map[key]` to get or set values
- **Iterator pairs** — `it->first` is key, `it->second` is value
- **Efficient lookup** — O(log n) time complexity for access
- **Automatic insertion** — Accessing non-existent key creates it with default value
