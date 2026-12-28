#pragma once
#include "../database/Database.h"
#include "../models/Book.h"
#include <string>
#include <vector>

class BookRepository {
public:
    explicit BookRepository(Database& db) : db_(db) {}

    Book add(const std::wstring& title, const std::wstring& author, const std::wstring& category);
    bool removeById(int id);
    Book* findById(int id);
    const std::vector<Book>& all() const;
    std::vector<Book> search(const std::wstring& query) const;

private:
    Database& db_;
};
