#include "Library.h"
#include <iostream>
using namespace std;

// ========== 查找辅助 ==========

Book* Library::findBook(int id) {
    for (auto& b : books) {
        if (b.id == id) return &b;
    }
    return nullptr;
}

Student* Library::findStudent(int id) {
    for (auto& s : students) {
        if (s.id == id) return &s;
    }
    return nullptr;
}

// ========== 图书管理 ==========

void Library::addBook() {
    int id;
    string title, author;
    cout << "请输入图书ID: "; cin >> id;
    if (findBook(id)) {
        cout << "该ID已存在！" << endl;
        return;
    }
    cout << "请输入书名: "; cin >> title;
    cout << "请输入作者: "; cin >> author;
    books.emplace_back(id, title, author);
    cout << "添加成功！";
    cout << endl;
}

void Library::deleteBook() {
    int id;
    cout << "请输入要删除的图书ID: "; cin >> id;
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->id == id) {
            if (it->isBorrowed) {
                cout << "该图书已被借出，无法删除！" << endl;
                return;
            }
            books.erase(it);
            cout << "删除成功！" << endl;
            return;
        }
    }
    cout << "未找到该图书！" << endl;
}

void Library::searchBook() {
    int id;
    cout << "请输入图书ID: "; cin >> id;
    Book* b = findBook(id);
    if (b) {
        b->display();
    } else {
        cout << "未找到该图书！" << endl;
    }
}

void Library::displayAllBooks() {
    if (books.empty()) {
        cout << "暂无图书！" << endl;
        return;
    }
    cout << "===== 所有图书 =====" << endl;
    for (const auto& b : books) {
        b.display();
    }
}

// ========== 学生管理 ==========

void Library::addStudent() {
    int id;
    string name;
    cout << "请输入学生ID: "; cin >> id;
    if (findStudent(id)) {
        cout << "该ID已存在！" << endl;
        return;
    }
    cout << "请输入姓名: "; cin >> name;
    students.emplace_back(id, name);
    cout << "添加成功！" << endl;
}

void Library::deleteStudent() {
    int id;
    cout << "请输入要删除的学生ID: "; cin >> id;
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->id == id) {
            if (!it->borrowedBookIds.empty()) {
                cout << "该学生有未归还图书，无法删除！" << endl;
                return;
            }
            students.erase(it);
            cout << "删除成功！" << endl;
            return;
        }
    }
    cout << "未找到该学生！" << endl;
}

void Library::searchStudent() {
    int id;
    cout << "请输入学生ID: "; cin >> id;
    Student* s = findStudent(id);
    if (s) {
        s->display();
    } else {
        cout << "未找到该学生！" << endl;
    }
}

void Library::displayAllStudents() {
    if (students.empty()) {
        cout << "暂无学生！" << endl;
        return;
    }
    cout << "===== 所有学生 =====" << endl;
    for (const auto& s : students) {
        s.display();
    }
}

// ========== 借还操作 ==========

void Library::borrowBook() {
    int sid, bid;
    cout << "请输入学生ID: "; cin >> sid;
    cout << "请输入图书ID: "; cin >> bid;

    Student* s = findStudent(sid);
    Book* b = findBook(bid);
    if (!s) { cout << "学生不存在！" << endl; return; }
    if (!b) { cout << "图书不存在！" << endl; return; }
    if (b->isBorrowed) { cout << "图书已被借出！" << endl; 
    return; 
    }

    b->isBorrowed = true;
    s->borrowBook(bid);
    cout << "借阅成功！" << endl;
}

void Library::returnBook() {
    int sid, bid;
    cout << "请输入学生ID: "; cin >> sid;
    cout << "请输入图书ID: "; cin >> bid;

    Student* s = findStudent(sid);
    Book* b = findBook(bid);
    if (!s) { cout << "学生不存在！" << endl; return; }
    if (!b) { cout << "图书不存在！" << endl; return; }
    if (!s->hasBorrowed(bid)) { cout << "该学生未借阅此书！" << endl; return; }

    b->isBorrowed = false;
    s->returnBook(bid);
    cout << "归还成功！" << endl;
}

// ========== 菜单 ==========

void Library::showMainMenu() {
    cout << "\n===== 图书管理系统 =====" << endl;
    cout << "1. 图书管理" << endl;
    cout << "2. 学生管理" << endl;
    cout << "3. 借阅图书" << endl;
    cout << "4. 归还图书" << endl;
    cout << "0. 退出" << endl;
    cout << "请选择: ";
}

void Library::showBookMenu() {
    cout << "\n--- 图书管理 ---" << endl;
    cout << "1. 添加图书" << endl;
    cout << "2. 删除图书" << endl;
    cout << "3. 查找图书" << endl;
    cout << "4. 显示所有图书" << endl;
    cout << "0. 返回主菜单" << endl;
    cout << "请选择: ";
}

void Library::showStudentMenu() {
    cout << "\n--- 学生管理 ---" << endl;
    cout << "1. 添加学生" << endl;
    cout << "2. 删除学生" << endl;
    cout << "3. 查找学生" << endl;
    cout << "4. 显示所有学生" << endl;
    cout << "0. 返回主菜单" << endl;
    cout << "请选择: ";
}

void Library::run() {
    int choice, subChoice;
    while (true) {
        showMainMenu();
        cin >> choice;
        if (choice == 0) {
            cout << "感谢使用，再见！" << endl;
            break;
        }
        switch (choice) {
        case 1:
            while (true) {
                showBookMenu();
                cin >> subChoice;
                if (subChoice == 0) break;
                switch (subChoice) {
                case 1: addBook(); break;
                case 2: deleteBook(); break;
                case 3: searchBook(); break;
                case 4: displayAllBooks(); break;
                default: cout << "无效选择！" << endl;
                }
            }
            break;
        case 2:
            while (true) {
                showStudentMenu();
                cin >> subChoice;
                if (subChoice == 0) break;
                switch (subChoice) {
                case 1: addStudent(); break;
                case 2: deleteStudent(); break;
                case 3: searchStudent(); break;
                case 4: displayAllStudents(); break;
                default: cout << "无效选择！" << endl;
                }
            }
            break;
        case 3: borrowBook(); break;
        case 4: returnBook(); break;
        default: cout << "无效选择！" << endl;
        }
    }
}