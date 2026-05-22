#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include "Book.h"
#include "Student.h"
using namespace std;

class Library {
private:
    vector<Book> books;
    vector<Student> students;

    Book* findBook(int id);
    Student* findStudent(int id);

public:
    // 图书管理
    void addBook();
    void deleteBook();
    void searchBook();
    void displayAllBooks();

    // 学生管理
    void addStudent();
    void deleteStudent();
    void searchStudent();
    void displayAllStudents();

    // 借还操作
    void borrowBook();
    void returnBook();

    // 主菜单
    void run();
    void showMainMenu();
    void showBookMenu();
    void showStudentMenu();
};

#endif