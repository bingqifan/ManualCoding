// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// String views / 字符串视图
// 函数按单字节分隔符切分，保留首尾和中间空字段。空串含一个空字段，非空字段直接引用输入内存。
// std::vector<std::string_view> split(std::string_view, char);
#include "check.hpp"

int main() {
    CHECK(split("", ',') == std::vector<std::string_view>{""});
    std::string text = ",ab,,cd,";
    auto v = split(text, ',');
    CHECK(v == std::vector<std::string_view>{"", "ab", "", "cd", ""});
    CHECK(v[1].data() == text.data() + 1 && v[3].data() == text.data() + 5);
    text[1] = 'z';
    CHECK(v[1] == "zb");
    CHECK(split("abc", ':') == std::vector<std::string_view>{"abc"});
}
