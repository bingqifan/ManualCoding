// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Move semantics / 移动语义
// Buffer 通过 unique_ptr 管理字节数组，支持移动构造与赋值，禁止复制。移出对象的长度归零，指针为空。
// class Buffer { public: explicit Buffer(std::size_t); std::size_t size() const; unsigned char* data(); Buffer(Buffer&&); Buffer& operator=(Buffer&&); };
#include "check.hpp"

int main() {
    static_assert(!std::is_copy_constructible_v<Buffer> && !std::is_copy_assignable_v<Buffer>);
    Buffer a(4096);
    CHECK(a.size() == 4096 && a.data());
    auto p = a.data();
    p[4095] = 42;
    Buffer b(std::move(a));
    CHECK(a.size() == 0 && !a.data());
    CHECK(b.size() == 4096 && b.data() == p);
    Buffer c(3);
    c = std::move(b);
    CHECK(!b.data() && b.size() == 0);
    CHECK(c.size() == 4096 && c.data() == p && c.data()[4095] == 42);
    Buffer empty(0);
    c = std::move(empty);
    CHECK(c.size() == 0);
}
