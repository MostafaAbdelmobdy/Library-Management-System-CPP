#include "LoanRepository.h"

void LoanRepository::recordBorrow(int bookId, const std::wstring& borrowerName) {
    Loan l;
    l.id = db_.nextLoanId();
    l.bookId = bookId;
    l.borrowerName = borrowerName;
    l.active = true;
    db_.loans().push_back(l);
    db_.save();
}

void LoanRepository::recordReturn(int bookId) {
    for (auto& l : db_.loans()) {
        if (l.bookId == bookId && l.active) {
            l.active = false;
        }
    }
    db_.save();
}
