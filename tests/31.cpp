// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Compare exchange / 单次初始化标记
// 每个对象用 compare_exchange 争取一次初始化权。只有获胜的调用返回 true。
// class InitFlag { public: bool tryInit(); };
#include "check.hpp"

int main() {
    InitFlag flag;
    std::atomic<int> wins{0};
    practice::parallel(32, [&](int) { if (flag.tryInit()) ++wins; });
    CHECK(wins == 1 && !flag.tryInit());
    CHECK(InitFlag{}.tryInit());
}
