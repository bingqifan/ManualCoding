// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Mutex counter / 互斥计数
// 计数器从零开始，mutex 保护并发读写，每次递增一。
// class Counter { public: void increment(); int value() const; };
#include "check.hpp"

int main() {
    Counter c;
    CHECK(c.value() == 0);
    practice::parallel(8, [&](int) {
        for (int i = 0; i < 10000; ++i) c.increment();
        CHECK(c.value() >= 10000);
    });
    CHECK(c.value() == 80000);
    CHECK(Counter{}.value() == 0);
}
