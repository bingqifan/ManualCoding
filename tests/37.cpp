// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Call once / 一次性初始化
// 每个对象使用 call_once 使回调仅成功一次。异常传给调用方，后续调用可重试。
// class Initializer { public: void run(std::function<void()> init); };
#include "check.hpp"

int main() {
    Initializer init;
    bool caught = false;
    try { init.run([] { throw std::runtime_error("retry"); }); }
    catch (const std::runtime_error&) { caught = true; }
    CHECK(caught);
    std::atomic<int> calls{0};
    practice::parallel(16, [&](int) {
        init.run([&] { ++calls; });
        CHECK(calls == 1);
    });
    Initializer next;
    next.run([&] { ++calls; });
    CHECK(calls == 2);
}
