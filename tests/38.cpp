// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Promise and future / 异步结果
// 工作线程执行回调，promise 和 future 将结果或异常交回调用线程，函数在退出前回收线程。
// int compute(std::function<int()> task);
#include "check.hpp"

int main() {
    auto caller = std::this_thread::get_id();
    CHECK(compute([&] {
        CHECK(std::this_thread::get_id() != caller);
        return -17;
    }) == -17);
    bool caught = false;
    try { compute([]() -> int { throw std::logic_error("worker"); }); }
    catch (const std::logic_error& e) { caught = std::string(e.what()) == "worker"; }
    CHECK(caught);
    CHECK(compute([] { return 0; }) == 0);
}
