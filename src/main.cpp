#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include "Library.h"

using namespace std;

vector<Book> books;

// ✅ Load data + create file if missing
void loadData() {
    ifstream file("books.txt");

    // create file if not exists
    if (!file) {
        ofstream newFile("books.txt");
        newFile.close();
        return;
    }

    string line;
    books.clear();

    while (getline(file, line)) {
        if (!line.empty()) {
            books.push_back(Book::fromString(line));
        }
    }
}

// ✅ Save data
void saveData() {
    ofstream file("books.txt");

    for (auto &b : books) {
        file << b.toString() << endl;
    }
}

// ➕ Add Book
void addBook() {
    int id;
    string name;

    cout << "\nEnter ID: ";
    cin >> id;

    for (auto &b : books) {
        if (b.getId() == id) {
            cout << "❌ ID already exists\n";
            return;
        }
    }

    cout << "Enter Name: ";
    cin >> name;

    books.push_back(Book(id, name));
    saveData();

    cout << "✅ Book added\n";
}

// 📋 View Books
void viewBooks() {
    if (books.empty()) {
        cout << "No books available\n";
        return;
    }

    cout << "\n----------------------------------\n";
    cout << "ID | Name | Status\n";
    cout << "----------------------------------\n";

    for (auto &b : books) {
        cout << b.getId() << " | " << b.getName()
             << " | " << (b.isIssued() ? "Issued" : "Available") << endl;
    }
}

// 🔍 Search Book
void searchBook() {
    int id;
    cout << "Enter ID to search: ";
    cin >> id;

    for (auto &b : books) {
        if (b.getId() == id) {
            cout << "\nFound:\n";
            cout << b.getId() << " | " << b.getName()
                 << " | " << (b.isIssued() ? "Issued" : "Available") << endl;
            return;
        }
    }

    cout << "❌ Book not found\n";
}

// 📖 Issue Book
void issueBook() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (auto &b : books) {
        if (b.getId() == id) {
            if (b.isIssued()) {
                cout << "❌ Already issued\n";
            } else {
                b.issueBook();
                saveData();
                cout << "✅ Book issued\n";
            }
            return;
        }
    }

    cout << "❌ Book not found\n";
}

// 🔄 Return Book
void returnBook() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (auto &b : books) {
        if (b.getId() == id) {
            if (!b.isIssued()) {
                cout << "❌ Already available\n";
            } else {
                b.returnBook();
                saveData();
                cout << "✅ Book returned\n";
            }
            return;
        }
    }

    cout << "❌ Book not found\n";
}

// 🗑️ Delete Book
void deleteBook() {
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getId() == id) {
            books.erase(it);
            saveData();
            cout << "✅ Book deleted\n";
            return;
        }
    }

    cout << "❌ Book not found\n";
}

// 🔄 Sort by ID
void sortById() {
    sort(books.begin(), books.end(), [](Book a, Book b) {
        return a.getId() < b.getId();
    });

    cout << "✅ Sorted by ID\n";
}

// 🔄 Sort by Name
void sortByName() {
    sort(books.begin(), books.end(), [](Book a, Book b) {
        return a.getName() < b.getName();
    });

    cout << "✅ Sorted by Name\n";
}

// 🚀 MAIN
int main() {
    loadData();

    int choice;

    while (true) {
        cout << "\n===== 📚 Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Delete Book\n";
        cout << "6. Search Book\n";
        cout << "7. Sort by ID\n";
        cout << "8. Sort by Name\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: deleteBook(); break;
            case 6: searchBook(); break;
            case 7: sortById(); break;
            case 8: sortByName(); break;
            case 9:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "❌ Invalid choice\n";
        }
    }
}