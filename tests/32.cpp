// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Unique lock / 主动解锁
// 对象用 unique_lock 将初始为零的值加一，主动解锁后同步调用回调，传入当次更新后的快照。回调可重入。
// class Store { public: void update(std::function<void(int)> after); };
#include "check.hpp"

int main() {
    Store store;
    std::vector<int> seen;
    store.update([&](int x) {
        seen.push_back(x);
        store.update([&](int y) { seen.push_back(y); });
    });
    CHECK(seen == std::vector<int>{1, 2});
    std::atomic<int> count{0};
    practice::parallel(8, [&](int) {
        store.update([&](int x) { CHECK(x >= 3 && x <= 10); ++count; });
    });
    CHECK(count == 8);
}
