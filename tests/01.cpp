// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Const references / const 与引用
// 函数通过常量引用接收容器并返回元素总和。空容器的结果为 0，结果可能超出 int 范围。
// long long sum(const std::vector<int>&);
#include "check.hpp"

int main() {
    static_assert(std::is_same_v<decltype(&sum), long long (*)(const std::vector<int>&)>);
    CHECK(sum({}) == 0);
    CHECK(sum({-7}) == -7);
    CHECK(sum({4, -6, 4, 0}) == 2);
    CHECK(sum({INT_MAX, INT_MAX}) == 2LL * INT_MAX);
    const std::vector<int> large(100000, -3);
    CHECK(sum(large) == -300000);
}
