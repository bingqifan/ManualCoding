// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Lower bound / 有序查找
// 函数用 lower_bound 返回升序数组中首个大于等于目标的下标。所有元素都较小时结果为数组长度。
// std::size_t lowerIndex(const std::vector<int>&, int target);
#include "check.hpp"

int main() {
    CHECK(lowerIndex({}, 1) == 0);
    const std::vector<int> v{-3, 1, 1, 1, 5};
    CHECK(lowerIndex(v, -9) == 0);
    CHECK(lowerIndex(v, 1) == 1);
    CHECK(lowerIndex(v, 2) == 4);
    CHECK(lowerIndex(v, 6) == v.size());
}
