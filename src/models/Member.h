#pragma once
#include <string>

struct Member {
    int id{};
    std::wstring memberCode;
    std::wstring fullName;
    std::wstring email;
    bool active = true;
};
