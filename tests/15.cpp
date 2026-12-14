// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Iterator safety / 迭代器安全删除
// 函数在遍历时删除值严格小于阈值的键值对。
// void eraseBelow(std::unordered_map<int,int>&, int threshold);
#include "check.hpp"

int main() {
    std::unordered_map<int,int> m;
    eraseBelow(m, 0);
    CHECK(m.empty());
    for (int i = 0; i < 10000; ++i) m[i] = i % 3;
    eraseBelow(m, 2);
    CHECK(m.size() == 3333);
    for (const auto& x : m) CHECK(x.first % 3 == 2 && x.second == 2);
    eraseBelow(m, 3);
    CHECK(m.empty());
}
