#include "MemberRepository.h"

bool MemberRepository::add(const Member& member) {
    Member m = member;
    m.id = db_.nextMemberId();
    db_.members().push_back(m);
    return true;
}

const std::vector<Member>& MemberRepository::all() const {
    return db_.members();
}
