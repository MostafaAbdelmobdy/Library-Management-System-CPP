#include "BookRepository.h"
#include <algorithm>
#include <cwctype>

static std::wstring toLowerW(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t ch) {
        return static_cast<wchar_t>(std::towlower(ch));
    });
    return s;
}

Book BookRepository::add(const std::wstring& title, const std::wstring& author, const std::wstring& category) {
    Book b;
    b.id = db_.nextBookId();
    b.title = title;
    b.author = author;
    b.category = category.empty() ? L"General" : category;
    b.available = true;
    db_.books().push_back(b);
    db_.save();
    return b;
}

bool BookRepository::removeById(int id) {
    auto& list = db_.books();
    auto it = std::remove_if(list.begin(), list.end(), [id](const Book& b) {
        return b.id == id;
    });
    if (it == list.end()) return false;
    list.erase(it, list.end());
    db_.save();
    return true;
}

Book* BookRepository::findById(int id) {
    for (auto& b : db_.books()) {
        if (b.id == id) return &b;
    }
    return nullptr;
}

const std::vector<Book>& BookRepository::all() const {
    return db_.books();
}

std::vector<Book> BookRepository::search(const std::wstring& query) const {
    std::wstring q = toLowerW(query);
    if (q.empty()) return db_.books();

    std::vector<Book> out;
    for (const auto& b : db_.books()) {
        std::wstring hay = toLowerW(b.title + L" " + b.author + L" " + b.category + L" " + b.borrower);
        if (hay.find(q) != std::wstring::npos) {
            out.push_back(b);
        }
    }
    return out;
}
