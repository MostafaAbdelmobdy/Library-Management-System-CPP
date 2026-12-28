#pragma once
#include "../database/Database.h"
#include "../models/Member.h"
#include <vector>

class MemberRepository {
public:
    explicit MemberRepository(Database& db) : db_(db) {}
    bool add(const Member& member);
    const std::vector<Member>& all() const;
private:
    Database& db_;
};
