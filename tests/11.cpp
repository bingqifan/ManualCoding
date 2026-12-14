// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Sliding window / 滑动窗口
// 函数使用 deque 返回各窗口最大值。窗口长度为零或超出输入长度时，函数返回空数组。
// std::vector<int> maxima(const std::vector<int>&, std::size_t k);
#include "check.hpp"

int main() {
    CHECK(maxima({}, 1).empty());
    CHECK(maxima({1}, 0).empty() && maxima({1}, 2).empty());
    CHECK(maxima({-3, -2}, 1) == std::vector<int>{-3, -2});
    CHECK(maxima({4, 4, -3, 1, -1}, 2) == std::vector<int>{4, 4, 1, 1});
    CHECK(maxima(std::vector<int>(100000, -1), 50000) == std::vector<int>(50001, -1));
}
