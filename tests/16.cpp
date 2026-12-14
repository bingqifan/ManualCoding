// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Two Sum / 两数之和
// 函数返回任一对下标 i < j，使对应数之和等于目标。无解时函数返回空值。
// std::optional<std::pair<int,int>> twoSum(const std::vector<int>&, int target);
#include "check.hpp"

int main() {
    CHECK(!twoSum({}, 0) && !twoSum({3}, 6));
    CHECK(twoSum({3, 3}, 6) == std::make_pair(0, 1));
    CHECK(twoSum({4, -2, 6}, 4) == std::make_pair(1, 2));
    CHECK(!twoSum({INT_MAX, 1}, INT_MIN));
    CHECK(!twoSum({1, 2, 3}, 9));
}
