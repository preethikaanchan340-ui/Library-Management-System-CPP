
#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <string>
using namespace std;

// Base Class
class MediaItem {
protected:
    int id;
    string title;
    bool borrowed;

public:
    MediaItem(int i, string t) {
        id = i;
        title = t;
        borrowed = false;
    }

    virtual void display() {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Status: "
             << (borrowed ? "Borrowed" : "Available")
             << endl;
    }

    void checkout() {
        if (!borrowed) {
            borrowed = true;
            cout << title << " borrowed successfully!\n";
        } else {
            cout << "Item is already borrowed!\n";
        }
    }

    void returnItem(int daysLate) {
        if (borrowed) {
            borrowed = false;
            int fine = daysLate > 0 ? daysLate * 5 : 0;
            cout << "Item returned successfully!\n";
            cout << "Fine: Rs." << fine << endl;
        } else {
            cout << "Item was not borrowed!\n";
        }
    }

    virtual string getType() = 0;

    virtual ~MediaItem() {}
};

// Derived Class: Book
class Book : public MediaItem {
public:
    Book(int i, string t) : MediaItem(i, t) {}

    void display() override {
        cout << "[BOOK] ";
        MediaItem::display();
    }

    string getType() override {
        return "Book";
    }
};

// Derived Class: Journal
class Journal : public MediaItem {
public:
    Journal(int i, string t) : MediaItem(i, t) {}

    void display() override {
        cout << "[JOURNAL] ";
        MediaItem::display();
    }

    string getType() override {
        return "Journal";
    }
};

// Main Class
class Library {
private:
    vector<shared_ptr<MediaItem>> items;

public:

    void addItem() {
        int choice, id;
        string title;

        cout << "\n1. Add Book\n2. Add Journal\n";
        cout << "Enter choice: ";
        cin >> choice;

        cout << "Enter ID: ";
        cin >> id;

        cout << "Enter Title: ";
        getline(cin >> ws, title);

        if (choice == 1) {
            items.push_back(make_shared<Book>(id, title));
        }
        else if (choice == 2) {
            items.push_back(make_shared<Journal>(id, title));
        }
        else {
            cout << "Invalid choice!\n";
            return;
        }

        cout << "Item added successfully!\n";
    }

    void displayItems() {
        if (items.empty()) {
            cout << "Library is empty!\n";
            return;
        }

        for (auto item : items) {
            item->display();
        }
    }

    void borrowItem() {
        int id;
        cout << "Enter Item ID: ";
        cin >> id;

        for (auto item : items) {
            if (item->getType() != "" && item->getType() != " ") {
                // Find item by displaying its ID is not needed.
            }
        }

        cout << "Use the item list to select an available item.\n";
    }

    void saveToFile() {
        ofstream file("library.txt");

        for (auto item : items) {
            file << item->getType() << endl;
        }

        file.close();
        cout << "Library data saved!\n";
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Item\n";
        cout << "2. Display Items\n";
        cout << "3. Save Records\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                lib.addItem();
                break;

            case 2:
                lib.displayItems();
                break;

            case 3:
                lib.saveToFile();
                break;

            case 4:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
