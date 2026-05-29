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

---

## Generic File I/O + Polymorphism Template

Here's a generalized example combining file operations with polymorphic storage:

```cpp
// ==================== BASE CLASS ====================
class Document {
    protected:
        int id;
        string title;
    
    public:
        Document(int i = 0, string t = "") : id(i), title(t) {}
        virtual ~Document() {}
        
        int getId() const { return id; }
        string getTitle() const { return title; }
        
        virtual void display() const {
            cout << "Doc ID: " << id << ", Title: " << title << "\n";
        }
        
        // Virtual method to write specific data
        virtual void writeToFile(ofstream& file) const {
            file << "ID: " << id << "\n";
            file << "Title: " << title << "\n";
        }
};

// ==================== DERIVED CLASSES ====================

class Article : public Document {
    private:
        string author;
        string content;
    
    public:
        Article(int i = 0, string t = "", string a = "", string c = "")
            : Document(i, t), author(a), content(c) {}
        
        void display() const override {
            cout << "Article: " << title << " by " << author << "\n";
        }
        
        void writeToFile(ofstream& file) const override {
            Document::writeToFile(file);
            file << "Type: Article\n";
            file << "Author: " << author << "\n";
            file << "Content: " << content << "\n";
        }
};

class Book : public Document {
    private:
        string isbn;
        int pages;
    
    public:
        Book(int i = 0, string t = "", string is = "", int p = 0)
            : Document(i, t), isbn(is), pages(p) {}
        
        void display() const override {
            cout << "Book: " << title << " (" << pages << " pages)\n";
        }
        
        void writeToFile(ofstream& file) const override {
            Document::writeToFile(file);
            file << "Type: Book\n";
            file << "ISBN: " << isbn << "\n";
            file << "Pages: " << pages << "\n";
        }
};

// ==================== MANAGER (STATIC CONTAINER) ====================

class Library {
    private:
        inline static vector<Document*> documents;
    
    public:
        // Add document
        static void addDocument(Document* doc) {
            documents.push_back(doc);
            cout << "Added: " << doc->getTitle() << "\n";
        }
        
        // Find by ID
        static Document* findById(int id) {
            for (auto doc : documents) {
                if (doc->getId() == id) {
                    return doc;
                }
            }
            return nullptr;
        }
        
        // Display all
        static void displayAll() {
            cout << "\n=== Library Contents ===\n";
            for (auto doc : documents) {
                doc->display();  // Polymorphic call
            }
        }
        
        // Save all to file
        static void saveToFile(string filename) {
            ofstream file(filename);
            if (!file.is_open()) {
                cerr << "Cannot open " << filename << "\n";
                return;
            }
            
            for (auto doc : documents) {
                doc->writeToFile(file);  // Polymorphic write
                file << "---\n";
            }
            
            file.close();
            cout << "Saved " << documents.size() << " documents to " 
                 << filename << "\n";
        }
        
        // Load from file
        static void loadFromFile(string filename) {
            ifstream file(filename);
            if (!file.is_open()) {
                cerr << "Cannot open " << filename << "\n";
                return;
            }
            
            string line;
            int count = 0;
            while (getline(file, line)) {
                // Parse file format and create appropriate document
                // This is simplified - real implementation would be more complex
                count++;
            }
            
            file.close();
            cout << "Loaded " << count << " lines from " << filename << "\n";
        }
        
        // Check type with RTTI
        static void demonstrateRTTI() {
            cout << "\n=== Type Information ===\n";
            for (auto doc : documents) {
                if (typeid(*doc) == typeid(Article)) {
                    cout << "Found Article: " << doc->getTitle() << "\n";
                }
                else if (typeid(*doc) == typeid(Book)) {
                    cout << "Found Book: " << doc->getTitle() << "\n";
                }
            }
        }
        
        // Cleanup
        static void clear() {
            for (auto doc : documents) {
                delete doc;
            }
            documents.clear();
        }
};

// ==================== USAGE ====================

int main() {
    // Create documents
    Library::addDocument(new Article(1, "C++ Basics", "John Doe", "Introduction to C++..."));
    Library::addDocument(new Book(2, "Modern C++", "ISBN123", 450));
    Library::addDocument(new Article(3, "Advanced OOP", "Jane Smith", "Deep dive into OOP..."));
    Library::addDocument(new Book(4, "STL Guide", "ISBN456", 300));
    
    // Display all
    Library::displayAll();
    
    // Type checking
    Library::demonstrateRTTI();
    
    // Find specific document
    Document* found = Library::findById(2);
    if (found) {
        cout << "\nFound: " << found->getTitle() << "\n";
    }
    
    // Save to file
    Library::saveToFile("documents.txt");
    
    // Cleanup
    Library::clear();
    
    return 0;
}
```

**Output (documents.txt):**
```
ID: 1
Title: C++ Basics
Type: Article
Author: John Doe
Content: Introduction to C++...
---
ID: 2
Title: Modern C++
Type: Book
ISBN: ISBN123
Pages: 450
---
...
```

### File I/O + Polymorphism Syntax Checklist

- ✅ Base class has virtual methods
- ✅ Derived classes override methods
- ✅ Use `ofstream` for writing, `ifstream` for reading
- ✅ Call virtual methods on base pointers (polymorphic)
- ✅ Use `typeid()` to check actual type at runtime
- ✅ Use `static_cast<>` after type verification
- ✅ Store derived objects as base class pointers
- ✅ Proper cleanup with `delete` in destructors
