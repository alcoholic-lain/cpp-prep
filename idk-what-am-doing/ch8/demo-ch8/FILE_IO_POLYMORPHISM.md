# File I/O & Polymorphism Demo - Notes Manager

This demo demonstrates **file input/output**, **inheritance with polymorphism**, **RTTI (Run-Time Type Information)**, and **static members**.

## Class Hierarchy

### Base Class: Note

Represents a text note with metadata:

```cpp
class Note {
    private:
        int id;
        string objet;
        string desc;
        string date;
    
    public:
        // Getters
        int getId() { return id; }
        string getDesc() { return desc; }
        string getDate() { return date; }
        string getO() { return objet; }  // Get objet (subject)
        
        // Setters
        void setId(int a) { id = a; }
        void setDesc(string d) { desc = d; }
        void setDate(string s) { date = s; }
        
        // Constructors
        Note() : id(0), objet(""), date(""), desc("") {}
        Note(int i, string o, string d, string da) 
            : id(i), objet(o), desc(d), date(da) {}
};
```

### Derived Class: Tag

A Tag is a Note that also tags a person:

```cpp
class Tag : public Note {
    private:
        string nom;  // Person's name
    
    public:
        string getN() { return nom; }
        
        Tag() : Note() { nom = "idk"; }
        Tag(int i, string o, string d, string da, string n) 
            : Note(i, o, d, da) { nom = n; }
        
        ~Tag() { cout << "D-t" << endl; }  // Destructor
};
```

## File I/O Operations

### Opening a File for Writing

```cpp
ofstream f;
f.open(o + ".txt");  // Create file with name based on subject
```

### Writing to File

```cpp
f << "id : " << (*it)->getId() << endl;
f << "description : " << (*it)->getDesc() << endl;
f << "date : " << (*it)->getDate() << endl;
```

### Closing File

```cpp
f.close();  // Implicitly called by destructor
```

## Run-Time Type Information (RTTI)

### Checking Type at Runtime

```cpp
typeid(**it) == typeid(Tag)  // Check if object is a Tag
```

- `typeid()` operator returns type information
- Compare types using `==` operator
- Allows runtime polymorphic behavior

### Type Casting

#### Static Cast (when type is known)
```cpp
Tag* t = static_cast<Tag*>(*it);  // Cast Note* to Tag*
f << "nom : " << t->getN() << endl;
```

## Static Members

### Static Vector (Shared by All Instances)

```cpp
class NoteManager {
    inline static vector<Note*> TabNote;  // Shared across all NoteManager objects
    
    public:
        // ...
};
```

- `inline static` — Initialized directly in class
- One copy shared by all instances
- Acts as a database of all notes

## NoteManager Methods

### Searching for Note

```cpp
vector<Note*>::iterator searchN(int id) {
    for(vector<Note*>::iterator it = TabNote.begin(); 
        it != TabNote.end(); ++it) {
        if(id == (*it)->getId()) {
            return it;  // Found
        }
    }
    return TabNote.end();  // Not found
}
```

### Searching for Tag Only

```cpp
vector<Note*>::iterator searchT(int id) {
    for(vector<Note*>::iterator it = TabNote.begin(); 
        it != TabNote.end(); ++it) {
        if(id == (*it)->getId() && typeid(**it) == typeid(Tag)) {
            return it;
        }
    }
    return TabNote.end();
}
```

### Adding a Note (with uniqueness check)

```cpp
void ajouterN(Note *n) {
    if (searchN(n->getId()) == TabNote.end()) {  // Not found
        TabNote.push_back(n);
    } else {
        cout << "Note already exist" << endl;  // Duplicate ID
    }
}
```

### Adding a Tag (with uniqueness check)

```cpp
void ajouterT(Tag *n) {
    if (searchN(n->getId()) == TabNote.end()) {
        TabNote.push_back(n);
    } else {
        cout << "Tag already exist" << endl;
    }
}
```

### Saving Notes to File by Subject

```cpp
void sauvegarder(string o) {
    ofstream f;
    f.open(o + ".txt");  // Create file named after subject
    
    for(vector<Note*>::iterator it = TabNote.begin(); 
        it != TabNote.end(); ++it) {
        
        if((*it)->getO() == o) {  // If subject matches
            f << "id : " << (*it)->getId() << endl;
            f << "description : " << (*it)->getDesc() << endl;
            f << "date : " << (*it)->getDate() << endl;
            
            // If it's a Tag, also save the person's name
            if(typeid(**it) == typeid(Tag)) {
                Tag* t = static_cast<Tag*>(*it);
                f << "nom : " << t->getN() << endl;
            }
        }
    }
    f.close();  // Auto-closes but explicit for clarity
}
```

## Key Concepts

| Concept | Usage |
|---------|-------|
| **ofstream** | Output file stream - writing |
| **ifstream** | Input file stream - reading |
| **open()** | Open file |
| **<<** | Write to file |
| **typeid()** | Get type information at runtime |
| **static_cast<>** | Convert pointer/reference types |
| **inline static** | Class member shared by all instances |

## Pointer Containers

### Storing Base Class Pointers

```cpp
vector<Note*> TabNote;  // Can store Note* or Tag* (derived class)
```

- Polymorphism: one container holds different types
- Must use pointers/references for inheritance to work with containers
- Dereference with `*` to access object

## File Operations Example

```cpp
// Create notes and tags
Note *n1 = new Note(1, "meeting", "discussed budget", "2024-01-15");
Tag *t1 = new Tag(2, "meeting", "action items", "2024-01-15", "John");

// Add to manager
NoteManager nm;
nm.ajouterN(n1);
nm.ajouterT(t1);

// Save all notes with subject "meeting" to file
nm.sauvegarder("meeting");  // Creates meeting.txt
```

**meeting.txt output:**
```
id : 1
description : discussed budget
date : 2024-01-15
id : 2
description : action items
date : 2024-01-15
nom : John
```

## Important Notes

- **RTTI** — Use `typeid()` to determine actual type at runtime
- **Polymorphism** — Base class pointers can point to derived objects
- **Static members** — Shared across all instances (act as global storage)
- **File I/O** — `ofstream` for writing, `ifstream` for reading
- **Memory management** — `new`/`delete` when using pointers in containers
- **Type casting** — Use `static_cast<>` after verifying type with `typeid()`
