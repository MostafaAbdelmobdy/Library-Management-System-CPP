# Library Management System (C++17 / Win32 GUI)

Clean, layered C++17 desktop application with a modern Dark Mode Win32 GUI and automatic text-file persistence (`library_data.txt`). No external dependencies or SQLite installation required.

## Architecture
- `src/models/` — Data structures (`Book`, `Member`, `Loan`)
- `src/database/` — In-memory store with UTF-8 file persistence (`Database`)
- `src/repositories/` — Data access layer (`BookRepository`, `MemberRepository`, `LoanRepository`)
- `src/services/` — Business rules (`LibraryService`)
- `src/main.cpp` — Modern Dark Mode Win32 GUI

## Features
- 15 pre-seeded books (automatically saved to `library_data.txt`)
- Live search across title, author, category, and borrower
- Borrow book with borrower name tracking
- Return book and delete book (with confirmation & protection against deleting borrowed books)
- Real-time statistics (Total / Available / Borrowed)

## Build & Run (Windows / Visual Studio 2022)
```bash
cmake -S . -B build
cmake --build build
```
Run `build/Debug/library_app.exe` (or press Run in VS Code).
