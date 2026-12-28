#include "LibraryService.h"

Book LibraryService::addBook(const std::wstring& title, const std::wstring& author, const std::wstring& category) {
    return books_.add(title, author, category);
}

bool LibraryService::borrowBook(int bookId, const std::wstring& borrowerName, std::wstring& errorMsg) {
    Book* b = books_.findById(bookId);
    if (!b) {
        errorMsg = L"Book not found.";
        return false;
    }
    if (!b->available) {
        errorMsg = L"This book is already borrowed.";
        return false;
    }
    std::wstring name = borrowerName.empty() ? L"Guest" : borrowerName;
    b->available = false;
    b->borrower = name;
    loans_.recordBorrow(bookId, name);
    return true;
}

bool LibraryService::returnBook(int bookId, std::wstring& errorMsg) {
    Book* b = books_.findById(bookId);
    if (!b) {
        errorMsg = L"Book not found.";
        return false;
    }
    if (b->available) {
        errorMsg = L"This book is already available.";
        return false;
    }
    b->available = true;
    b->borrower.clear();
    loans_.recordReturn(bookId);
    return true;
}

bool LibraryService::deleteBook(int bookId, std::wstring& errorMsg) {
    Book* b = books_.findById(bookId);
    if (!b) {
        errorMsg = L"Book not found.";
        return false;
    }
    if (!b->available) {
        errorMsg = L"Cannot delete a borrowed book. Return it first.";
        return false;
    }
    return books_.removeById(bookId);
}

std::vector<Book> LibraryService::searchBooks(const std::wstring& query) const {
    return books_.search(query);
}

LibraryStats LibraryService::getStats() const {
    LibraryStats s;
    for (const auto& b : books_.all()) {
        s.totalBooks++;
        if (b.available) s.availableBooks++;
        else s.borrowedBooks++;
    }
    return s;
}
