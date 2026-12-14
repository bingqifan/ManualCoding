// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Deep copies / 深拷贝
// IntArray 管理动态数组并实现析构、深拷贝构造和赋值。赋值支持不同长度和自赋值。
// class IntArray { public: explicit IntArray(std::size_t); std::size_t size() const; int& operator[](std::size_t); ~IntArray(); IntArray(const IntArray&); IntArray& operator=(const IntArray&); };
#include "check.hpp"

int main() {
    IntArray dest(1);
    {
        IntArray a(2);
        a[0] = 10;
        a[1] = -7;
        IntArray b(a);
        a[0] = 88;
        CHECK(b.size() == 2 && b[0] == 10);
        dest = b;
        b[1] = 5;
    }
    CHECK(dest.size() == 2 && dest[0] == 10 && dest[1] == -7);
    auto& alias = dest;
    dest = alias;
    CHECK(dest.size() == 2 && dest[0] == 10);
    IntArray empty(0);
    dest = empty;
    CHECK(dest.size() == 0);
}
