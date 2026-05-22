#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>
using namespace std;

class Student {
public:
    int id;
    string name;
    vector<int> borrowedBookIds;

    Student() : id(0), name("") {}
    Student(int id, string name) : id(id), name(name) {}

    void display() const;
    bool hasBorrowed(int bookId) const;
    void borrowBook(int bookId);
    void returnBook(int bookId);
};

#endif