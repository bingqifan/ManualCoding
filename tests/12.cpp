// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Brackets / 括号匹配
// 函数使用 stack 检查三种括号的匹配和嵌套，其他字符不影响结果。
// bool balanced(const std::string&);
#include "check.hpp"

int main() {
    CHECK(balanced("") && balanced("a{b[()]c}"));
    CHECK(!balanced("([)]"));
    CHECK(!balanced("]") && !balanced("(()"));
    CHECK(balanced(std::string(50000, '(') + std::string(50000, ')')));
}
