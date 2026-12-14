// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Set operations / 集合运算
// 函数依次返回交集、并集、左集合减右集合的差集。
// using IntSet = std::set<int>; std::array<IntSet, 3> setOps(const IntSet&, const IntSet&);
#include "check.hpp"

int main() {
    auto r = setOps({1, 2, 3}, {2, 4});
    CHECK(r[0] == IntSet{2});
    CHECK(r[1] == IntSet{1, 2, 3, 4});
    CHECK(r[2] == IntSet{1, 3});
    CHECK(setOps({1}, {})[2] == IntSet{1});
    CHECK(setOps({}, {1})[2].empty());
    CHECK(setOps({2}, {2})[2].empty());
}
