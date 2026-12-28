#pragma once
#include <string>

struct Loan {
    int id{};
    int bookId{};
    std::wstring borrowerName;
    std::wstring issueDate;
    std::wstring dueDate;
    std::wstring returnDate;
    bool active = true;
};
