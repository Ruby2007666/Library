#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool isBorrowed;

    Book() : id(0), title(""), author(""), isBorrowed(false) {}
    Book(int id, std::string title, std::string author)
        : id(id), title(title), author(author), isBorrowed(false) {}

    void display() const;
};

#endif