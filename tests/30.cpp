// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Atomic counter / 原子计数
// 计数器从零开始，仅用 atomic 保护计数，每次递增一。
// class AtomicCounter { public: void increment(); int value() const; };
#include "check.hpp"

int main() {
    AtomicCounter c;
    CHECK(c.value() == 0);
    practice::parallel(8, [&](int) {
        for (int i = 0; i < 25000; ++i) c.increment();
        CHECK(c.value() >= 25000);
    });
    CHECK(c.value() == 200000);
    CHECK(AtomicCounter{}.value() == 0);
}
