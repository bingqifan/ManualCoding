// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Blocking queue / 有界阻塞队列
// 正容量 FIFO 满时阻塞写入，空时阻塞读取。close 可重复调用，唤醒等待者，拒绝新写入并允许读完存量。关闭且读空后 pop 返回空值。
// class BlockingQueue { public: explicit BlockingQueue(std::size_t capacity); bool push(int); std::optional<int> pop(); void close(); };
#include "check.hpp"

int main() {
    using namespace std::chrono_literals;
    BlockingQueue q(1);
    CHECK(q.push(7));
    auto writer = std::async(std::launch::async, [&] { return q.push(8); });
    CHECK(writer.wait_for(50ms) == std::future_status::timeout);
    CHECK(q.pop() == 7 && writer.get());
    auto blocked = std::async(std::launch::async, [&] { return q.push(9); });
    CHECK(blocked.wait_for(50ms) == std::future_status::timeout);
    q.close();
    q.close();
    CHECK(!blocked.get() && !q.push(10));
    CHECK(q.pop() == 8 && !q.pop());

    BlockingQueue empty(2);
    auto reader = std::async(std::launch::async, [&] { return empty.pop(); });
    CHECK(reader.wait_for(50ms) == std::future_status::timeout);
    CHECK(empty.push(2) && reader.get() == 2);
    auto waiting = std::async(std::launch::async, [&] { return empty.pop(); });
    CHECK(waiting.wait_for(50ms) == std::future_status::timeout);
    empty.close();
    CHECK(!waiting.get());

    BlockingQueue stream(3);
    auto producer = std::async(std::launch::async, [&] {
        for (int i = 0; i < 5000; ++i) CHECK(stream.push(i));
        stream.close();
    });
    for (int i = 0; i < 5000; ++i) CHECK(stream.pop() == i);
    CHECK(!stream.pop());
    producer.get();
}
