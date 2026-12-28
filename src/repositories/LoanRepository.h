#pragma once
#include "../database/Database.h"
#include "../models/Loan.h"
#include <string>

class LoanRepository {
public:
    explicit LoanRepository(Database& db) : db_(db) {}
    void recordBorrow(int bookId, const std::wstring& borrowerName);
    void recordReturn(int bookId);
private:
    Database& db_;
};
