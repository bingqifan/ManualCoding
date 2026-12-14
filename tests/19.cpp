// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Unique ownership / 独占所有权
// 第一个函数创建并返回整数对象，第二个函数接收其所有权并原样传出。
// std::unique_ptr<int> makeNumber(int); std::unique_ptr<int> transfer(std::unique_ptr<int>);
#include "check.hpp"

int main() {
    auto a = makeNumber(-42);
    CHECK(a && *a == -42);
    auto address = a.get();
    auto b = transfer(std::move(a));
    CHECK(!a && b.get() == address && *b == -42);
    CHECK(!transfer(nullptr));
}
