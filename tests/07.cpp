// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Character counts / 字符计数
// 函数按字节统计每个字符的出现次数，包括内嵌的零字节。
// std::unordered_map<char, int> counts(const std::string&);
#include "check.hpp"

int main() {
    CHECK(counts("").empty());
    auto c = counts(std::string("a A\0a", 5));
    CHECK(c.size() == 4 && c.at('a') == 2);
    CHECK(c.at(' ') == 1 && c.at('A') == 1 && c.at('\0') == 1);
    CHECK(counts(std::string(100000, 'x')).at('x') == 100000);
}
