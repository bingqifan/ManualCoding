// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Concurrent map / 线程安全映射
// insert 覆盖同键旧值，find 返回值副本或空值，erase 返回是否删除。三个操作均支持并发。
// class ThreadSafeMap { public: void insert(int key, int value); std::optional<int> find(int key) const; bool erase(int key); };
#include "check.hpp"

int main() {
    ThreadSafeMap m;
    CHECK(!m.find(0) && !m.erase(0));
    m.insert(0, 4);
    m.insert(0, 5);
    CHECK(m.find(0) == 5);
    std::atomic<int> erased{0};
    practice::parallel(8, [&](int i) {
        if (m.erase(0)) ++erased;
        for (int j = 1; j <= 1000; ++j) {
            int key = i * 1000 + j;
            m.insert(key, i);
            CHECK(m.find(key) == i);
        }
    });
    CHECK(erased == 1 && !m.find(0));
    CHECK(m.find(8000) == 7);
}
