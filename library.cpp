#include <bits/stdc++.h>
using namespace std;

// ---------- Interface ----------
class Playable {
public:
    virtual void playSample() const = 0;
    virtual ~Playable() {}
};

// ---------- Base Class ----------
class LibraryItem {
protected:
    int id;
    string title;
    string author;
    bool available;
    int finePerDay;

public:
    LibraryItem(int id, const string &title, const string &author, int finePerDay = 10) {
        this->id = id;
        this->title = title;
        this->author = author;
        this->available = true;
        this->finePerDay = finePerDay;
    }

    virtual ~LibraryItem() {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }

    virtual void borrowItem(int durationDays) {
        if (!available) throw runtime_error("Item already borrowed!");
        if (durationDays <= 0) throw invalid_argument("Duration must be positive!");
        available = false;
    }

    virtual void returnItem(int overdueDays) {
        if (available) throw runtime_error("Item was not borrowed!");
        available = true;

        if (overdueDays > 0) {
            int fine = overdueDays * finePerDay;
            cout << "Fine due: Rs. " << fine << "\n";
        } else {
            cout << "Returned on time.\n";
        }
    }

    bool isAvailable() const { return available; }

    virtual void printDetails() const = 0;
};

// ---------- Derived Classes ----------
class Book : public LibraryItem {
    int pageCount;
public:
    Book(int id, const string &title, const string &author, int pages) 
        : LibraryItem(id, title, author) 
    {
        this->pageCount = pages;
    }

    int getPageCount() const { return pageCount; }

    void printDetails() const override {
        cout << "Book: " << title << " by " << author
             << " [Pages: " << pageCount
             << ", Available: " << (available ? "Yes" : "No") << "]\n";
    }
};

class Audiobook : public LibraryItem, public Playable {
    int durationMinutes;
public:
    Audiobook(int id, const string &title, const string &author, int duration) 
        : LibraryItem(id, title, author) 
    {
        this->durationMinutes = duration;
    }

    void playSample() const override {
        cout << "Playing 30-second sample of audiobook: " << title << "\n";
    }

    void printDetails() const override {
        cout << "Audiobook: " << title << " by " << author
             << " [Duration: " << durationMinutes << " mins"
             << ", Available: " << (available ? "Yes" : "No") << "]\n";
    }
};

class EMagazine : public LibraryItem {
    int issueNumber;
public:
    EMagazine(int id, const string &title, const string &author, int issue) 
        : LibraryItem(id, title, author) 
    {
        this->issueNumber = issue;
    }

    void archiveIssue() const {
        cout << "Archiving e-Magazine issue #" << issueNumber << "\n";
    }

    void printDetails() const override {
        cout << "E-Magazine: " << title << " [Issue #" << issueNumber
             << ", Available: " << (available ? "Yes" : "No") << "]\n";
    }
};

// ---------- Utility ----------
int parseDuration(const string &durationStr) {
    try {
        return stoi(durationStr);
    } catch (...) {
        throw invalid_argument("Invalid duration format: " + durationStr);
    }
}

// ---------- Manager ----------
class Library {
    unordered_map<int, LibraryItem*> items;

public:
    ~Library() {
        // free memory
        for (auto &pair : items) {
            delete pair.second;
        }
    }

    void addItem(LibraryItem* item) {
        if (items.count(item->getId())) {
            throw runtime_error("Item with same ID already exists!");
        }
        items[item->getId()] = item;
    }

    void searchByType(const string &type) {
        for (auto &pair : items) {
            if (type == "Book" && dynamic_cast<Book*>(pair.second)) {
                pair.second->printDetails();
            } else if (type == "Audiobook" && dynamic_cast<Audiobook*>(pair.second)) {
                pair.second->printDetails();
            } else if (type == "EMagazine" && dynamic_cast<EMagazine*>(pair.second)) {
                pair.second->printDetails();
            }
        }
    }

    LibraryItem* getItem(int id) {
        if (!items.count(id)) throw runtime_error("Item not found!");
        return items[id];
    }
};

// ---------- Demo ----------
int main() {
    Library lib;

    try {
        lib.addItem(new Book(1, "C++ Basics", "Bjarne", 350));
        lib.addItem(new Audiobook(2, "Clean Code", "Robert C. Martin", 480));
        lib.addItem(new EMagazine(3, "Tech Today", "Editorial Team", 45));

        cout << "\n--- Search: Audiobooks ---\n";
        lib.searchByType("Audiobook");

        LibraryItem* book = lib.getItem(1);
        book->borrowItem(parseDuration("7"));  // Borrow for 7 days
        book->returnItem(2);                   // Returned late by 2 days

        Audiobook* audio = dynamic_cast<Audiobook*>(lib.getItem(2));
        if (audio) audio->playSample();

        EMagazine* mag = dynamic_cast<EMagazine*>(lib.getItem(3));
        if (mag) mag->archiveIssue();

    } catch (const exception &ex) {
        cerr << "Error: " << ex.what() << "\n";
    }

    return 0;
}
