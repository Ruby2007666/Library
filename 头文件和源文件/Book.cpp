#include "Book.h"
#include <iostream>
using namespace std;

void Book::display() const {
    cout << "ID: " << id
              << "  书名: " << title
              << "  作者: " << author
              << "  状态: " << (isBorrowed ? "已借出" : "在馆") << endl;
}