#include "Library.h"
#include <sstream>

Book::Book(int i, string n, bool isIssued) {
    id = i;
    name = n;
    issued = isIssued;
}

int Book::getId() { return id; }
string Book::getName() { return name; }
bool Book::isIssued() { return issued; }

void Book::issueBook() { issued = true; }
void Book::returnBook() { issued = false; }

string Book::toString() {
    return to_string(id) + "," + name + "," + (issued ? "1" : "0");
}

Book Book::fromString(string data) {
    stringstream ss(data);
    string idStr, name, issuedStr;

    getline(ss, idStr, ',');
    getline(ss, name, ',');
    getline(ss, issuedStr, ',');

    return Book(stoi(idStr), name, issuedStr == "1");
}