cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(library_app WIN32
    src/main.cpp
    src/database/Database.cpp
    src/repositories/BookRepository.cpp
    src/repositories/MemberRepository.cpp
    src/repositories/LoanRepository.cpp
    src/services/LibraryService.cpp
)

target_include_directories(library_app PRIVATE src)
target_link_libraries(library_app PRIVATE comctl32)
