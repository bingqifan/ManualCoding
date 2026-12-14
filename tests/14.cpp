// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Top K / 最大的 K 个数
// 函数使用 priority_queue 降序返回最大的 k 个数并保留重复项。k 超过输入长度时结果包含全部元素。
// std::vector<int> topK(const std::vector<int>&, std::size_t k);
#include "check.hpp"

int main() {
    CHECK(topK({}, 2).empty() && topK({1}, 0).empty());
    CHECK(topK({3, -1, 4, 4, 2}, 3) == std::vector<int>{4, 4, 3});
    CHECK(topK({-7, -1}, 9) == std::vector<int>{-1, -7});
}
