// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Ring buffer / 循环缓冲区
// 缓冲区容量为正数，单次写入一个字节。缓冲区满时拒绝写入，读空时返回空值，读写遵循 FIFO。
// class RingBuffer { public: explicit RingBuffer(std::size_t); bool write(unsigned char); std::optional<unsigned char> read(); bool empty() const; bool full() const; };
#include "check.hpp"

int main() {
    RingBuffer one(1);
    CHECK(one.empty() && !one.full() && !one.read());
    CHECK(one.write(0) && one.full() && !one.write(255));
    CHECK(one.read() == 0 && one.empty());
    RingBuffer b(3);
    CHECK(b.write(255) && b.write(1) && b.write(2));
    CHECK(b.full() && !b.write(4));
    CHECK(b.read() == 255 && b.write(3));
    CHECK(b.read() == 1 && b.read() == 2 && b.read() == 3);
    CHECK(!b.read());
    for (int i = 0; i < 10000; ++i) {
        CHECK(b.write(i % 256));
        CHECK(b.read() == i % 256);
    }
}
