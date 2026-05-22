#include "Student.h"
#include <iostream>
#include <algorithm>
using namespace std;

void Student::display() const {
    cout << "ID: " << id << "  姓名: " << name;
    if (borrowedBookIds.empty()) {
        cout << "  未借阅任何图书";
    } else {
        cout << "  已借图书ID: ";
        for (int bid : borrowedBookIds) {
            cout << bid << " ";
        }
    }
    cout << endl;
}

bool Student::hasBorrowed(int bookId) const {
    return find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId) != borrowedBookIds.end();
}

void Student::borrowBook(int bookId) {
    borrowedBookIds.push_back(bookId);
}

void Student::returnBook(int bookId) {
    auto it = find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId);
    if (it != borrowedBookIds.end()) {
        borrowedBookIds.erase(it);
    }
}