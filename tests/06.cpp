// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Vector erasure / 删除偶数
// 函数使用 erase-remove 删除所有偶数，余下元素保留原顺序。
// void removeEven(std::vector<int>&);
#include "check.hpp"

int main() {
    std::vector<int> v;
    removeEven(v);
    CHECK(v.empty());
    v = {-2, -3, 0, 1, 1, 6, 4};
    removeEven(v);
    CHECK(v == std::vector<int>{-3, 1, 1});
    v.assign(100000, 2);
    removeEven(v);
    CHECK(v.empty());
}
