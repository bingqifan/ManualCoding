// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Const references / const 与引用
// 函数通过常量引用接收容器并返回元素总和。空容器的结果为 0，结果可能超出 int 范围。
// long long sum(const std::vector<int>&);
#include "check.hpp"

int main() {
    static_assert(std::is_same_v<decltype(&sum), long long (*)(const std::vector<int>&)>,
                  "Expected long long sum(const std::vector<int>&)");
    // Each case prints the same return value it checks, even when the check fails.
    auto checkSum = [](const char* input, const std::vector<int>& values, long long expected) {
        const auto actual = sum(values);
        std::cout << "sum(" << input << ")  actual=" << actual
                  << "  expected=" << expected << std::endl;
        CHECK(actual == expected);
    };
    checkSum("{}", {}, 0);
    checkSum("{-7}", {-7}, -7);
    checkSum("{4, -6, 4, 0}", {4, -6, 4, 0}, 2);
    checkSum("{INT_MAX, INT_MAX}", {INT_MAX, INT_MAX}, 2LL * INT_MAX);
    checkSum("100000 × -3", std::vector<int>(100000, -3), -300000);
}
