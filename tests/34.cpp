// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Condition variable / 条件变量
// Gate 初始关闭。wait 用条件变量等待，open 唤醒所有等待者并永久开启，先开启再等待也能返回。
// class Gate { public: void wait(); void open(); };
#include "check.hpp"

int main() {
    using namespace std::chrono_literals;
    Gate early;
    early.open();
    early.wait();
    Gate g;
    std::promise<void> entered;
    auto first = std::async(std::launch::async, [&] { entered.set_value(); g.wait(); });
    entered.get_future().wait();
    auto second = std::async(std::launch::async, [&] { g.wait(); });
    CHECK(first.wait_for(50ms) == std::future_status::timeout);
    g.open();
    first.get();
    second.get();
    g.wait();
}
