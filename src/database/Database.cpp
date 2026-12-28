#include "Database.h"
#define NOMINMAX
#include <windows.h>
#include <fstream>
#include <sstream>
#include <algorithm>

Database::Database(const std::string& filePath) : filePath_(filePath) {
    load();
}

std::string Database::toUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (size <= 1) return {};
    std::string out(size - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, &out[0], size, nullptr, nullptr);
    return out;
}

std::wstring Database::toWide(const std::string& s) {
    if (s.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    if (size <= 1) return {};
    std::wstring out(size - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &out[0], size);
    return out;
}

int Database::nextBookId() const {
    int maxId = 0;
    for (const auto& b : books_) {
        if (b.id > maxId) maxId = b.id;
    }
    return maxId + 1;
}

int Database::nextMemberId() const {
    int maxId = 0;
    for (const auto& m : members_) {
        if (m.id > maxId) maxId = m.id;
    }
    return maxId + 1;
}

int Database::nextLoanId() const {
    int maxId = 0;
    for (const auto& l : loans_) {
        if (l.id > maxId) maxId = l.id;
    }
    return maxId + 1;
}

void Database::seedDefaults() {
    books_ = {
        {1,  L"978-0132350884", L"Clean Code", L"Robert C. Martin", L"Programming", L"", true},
        {2,  L"978-0321563842", L"The C++ Programming Language", L"Bjarne Stroustrup", L"C++", L"", true},
        {3,  L"978-0262033848", L"Introduction to Algorithms", L"CLRS", L"Algorithms", L"", true},
        {4,  L"978-0201633610", L"Design Patterns", L"Gang of Four", L"Architecture", L"Omar", false},
        {5,  L"978-1491903995", L"Effective Modern C++", L"Scott Meyers", L"C++", L"", true},
        {6,  L"978-1119800361", L"Operating System Concepts", L"Silberschatz", L"Systems", L"", true},
        {7,  L"978-0132126953", L"Computer Networks", L"Andrew Tanenbaum", L"Networking", L"Salma", false},
        {8,  L"978-0078022159", L"Database System Concepts", L"Korth", L"Databases", L"", true},
        {9,  L"978-0134610993", L"Artificial Intelligence", L"Russell & Norvig", L"AI", L"", true},
        {10, L"978-0135957059", L"The Pragmatic Programmer", L"Hunt & Thomas", L"Software", L"", true},
        {11, L"978-1492078005", L"Head First Design Patterns", L"Eric Freeman", L"Architecture", L"", true},
        {12, L"978-0262035613", L"Deep Learning", L"Ian Goodfellow", L"AI", L"Karim", false},
        {13, L"978-1617292231", L"Grokking Algorithms", L"Aditya Bhargava", L"Algorithms", L"", true},
        {14, L"978-1736049112", L"System Design Interview", L"Alex Xu", L"Architecture", L"", true},
        {15, L"978-1593279288", L"Python Crash Course", L"Eric Matthes", L"Python", L"", true}
    };
    save();
}

bool Database::save() const {
    std::ofstream out(filePath_);
    if (!out.is_open()) return false;
    for (const auto& b : books_) {
        out << b.id << "|"
            << toUtf8(b.title) << "|"
            << toUtf8(b.author) << "|"
            << toUtf8(b.category) << "|"
            << toUtf8(b.borrower) << "|"
            << (b.available ? 1 : 0) << "\n";
    }
    return true;
}

bool Database::load() {
    std::ifstream in(filePath_);
    if (!in.is_open()) {
        seedDefaults();
        return true;
    }

    books_.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idS, titleS, authorS, catS, borrowerS, availS;
        std::getline(ss, idS, '|');
        std::getline(ss, titleS, '|');
        std::getline(ss, authorS, '|');
        std::getline(ss, catS, '|');
        std::getline(ss, borrowerS, '|');
        std::getline(ss, availS, '|');
        if (idS.empty()) continue;

        Book b;
        try {
            b.id = std::stoi(idS);
        } catch (...) {
            continue;
        }
        b.title = toWide(titleS);
        b.author = toWide(authorS);
        b.category = toWide(catS);
        b.borrower = toWide(borrowerS);
        b.available = (availS == "1");
        books_.push_back(b);
    }

    if (books_.empty()) {
        seedDefaults();
    }
    return true;
}
