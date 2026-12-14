// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Function templates / 函数模板
// 模板将数值限定在闭区间内，调用者保证 min ≤ max。
// template<class T> T clampValue(T value, T min, T max);
#include "check.hpp"

int main() {
    CHECK(clampValue<int>(-3, -2, 1) == -2);
    CHECK(clampValue(9, 2, 9) == 9);
    CHECK(clampValue(3, 4, 4) == 4);
    CHECK(clampValue<double>(0.25, -1.0, 1.0) == 0.25);
    CHECK(clampValue(2.5, 0.0, 1.5) == 1.5);
}
