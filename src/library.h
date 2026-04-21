#ifndef LIBRARY_H
#define LIBRARY_H

#include <string>
using namespace std;

class Book {
private:
    int id;
    string name;
    bool issued;

public:
    Book(int i, string n, bool isIssued = false);

    int getId();
    string getName();
    bool isIssued();

    void issueBook();
    void returnBook();

    string toString();
    static Book fromString(string data);
};

#endif