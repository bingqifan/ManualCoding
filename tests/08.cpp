// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// First unique byte / 首个不重复字符
// 函数按输入顺序返回第一个只出现一次的字节，找不到时返回空值。
// std::optional<char> firstUnique(const std::string&);
#include "check.hpp"

int main() {
    CHECK(!firstUnique(""));
    CHECK(!firstUnique("aabb"));
    CHECK(firstUnique("x") == 'x');
    CHECK(firstUnique("bzbac") == 'z');
    CHECK(firstUnique(std::string("x\0x", 3)) == '\0');
}
