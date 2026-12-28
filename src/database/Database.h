#pragma once
#include "../models/Book.h"
#include "../models/Member.h"
#include "../models/Loan.h"
#include <string>
#include <vector>

class Database {
public:
    explicit Database(const std::string& filePath = "library_data.txt");

    bool load();
    bool save() const;
    void seedDefaults();

    std::vector<Book>& books() { return books_; }
    const std::vector<Book>& books() const { return books_; }

    std::vector<Member>& members() { return members_; }
    const std::vector<Member>& members() const { return members_; }

    std::vector<Loan>& loans() { return loans_; }
    const std::vector<Loan>& loans() const { return loans_; }

    int nextBookId() const;
    int nextMemberId() const;
    int nextLoanId() const;

    static std::string toUtf8(const std::wstring& w);
    static std::wstring toWide(const std::string& s);

private:
    std::string filePath_;
    std::vector<Book> books_;
    std::vector<Member> members_;
    std::vector<Loan> loans_;
};
