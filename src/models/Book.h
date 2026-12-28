#pragma once
#include <string>

struct Book {
    int id{};
    std::wstring isbn;
    std::wstring title;
    std::wstring author;
    std::wstring category;
    std::wstring borrower;
    bool available = true;
};
