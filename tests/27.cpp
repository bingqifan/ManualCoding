// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Threads / 线程创建
// 函数创建三个不同的工作线程，各调用一次任务，参数分别为 0、1、2。函数等到三个线程结束后返回。
// void runThree(std::function<void(int)> task);
#include "check.hpp"

int main() {
    std::array<std::thread::id, 3> ids{};
    std::atomic<int> mask{0};
    std::promise<void> release;
    auto ready = release.get_future().share();
    runThree([&](int i) {
        CHECK(i >= 0 && i < 3);
        int old = mask.fetch_or(1 << i);
        CHECK(!(old & (1 << i)));
        ids[i] = std::this_thread::get_id();
        if ((old | (1 << i)) == 7) release.set_value();
        ready.wait();
    });
    CHECK(mask == 7);
    CHECK(std::set<std::thread::id>(ids.begin(), ids.end()).size() == 3);
    for (auto id : ids) CHECK(id != std::this_thread::get_id());
}
