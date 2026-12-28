#pragma once
#include "../repositories/BookRepository.h"
#include "../repositories/MemberRepository.h"
#include "../repositories/LoanRepository.h"
#include <string>
#include <vector>

struct LibraryStats {
    int totalBooks = 0;
    int availableBooks = 0;
    int borrowedBooks = 0;
};

class LibraryService {
public:
    LibraryService(BookRepository& books, MemberRepository& members, LoanRepository& loans)
        : books_(books), members_(members), loans_(loans) {}

    Book addBook(const std::wstring& title, const std::wstring& author, const std::wstring& category);
    bool borrowBook(int bookId, const std::wstring& borrowerName, std::wstring& errorMsg);
    bool returnBook(int bookId, std::wstring& errorMsg);
    bool deleteBook(int bookId, std::wstring& errorMsg);

    std::vector<Book> searchBooks(const std::wstring& query) const;
    LibraryStats getStats() const;

private:
    BookRepository& books_;
    MemberRepository& members_;
    LoanRepository& loans_;
    Database* dbRef_ = nullptr;
};
