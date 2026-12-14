// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Vector reallocation / 容器扩容
// 函数追加一个元素后返回原下标处元素的有效引用。调用方保证下标原先有效。复盘说明扩容时旧指针和迭代器的失效时机，禁止解引用失效地址。
// int& appendAndLocate(std::vector<int>&, std::size_t index, int value);
#include "check.hpp"

int main() {
    std::vector<int> v{3, 4};
    v.resize(v.capacity(), 7);
    auto n = v.size();
    int& a = appendAndLocate(v, 1, 9);
    CHECK(v.size() == n + 1 && v.back() == 9);
    CHECK(&a == &v[1] && a == 4);
    v.reserve(v.size() + 2);
    int& b = appendAndLocate(v, 0, 8);
    CHECK(&b == &v.front() && b == 3 && v.back() == 8);
}
