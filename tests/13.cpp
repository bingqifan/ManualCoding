// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Grid BFS / 网格最短路
// 函数使用 queue 从左上走到右下，每步上下左右移动一格。矩形网格中 . 可走、# 阻塞，空图或不可达时结果为 -1。
// int steps(const std::vector<std::string>&);
#include "check.hpp"

int main() {
    CHECK(steps({}) == -1 && steps({""}) == -1);
    CHECK(steps({"."}) == 0 && steps({"#"}) == -1);
    CHECK(steps({".#", "#."}) == -1);
    CHECK(steps({"..", ".#"}) == -1);
    CHECK(steps({"....", "###.", "....", ".###", "...."}) == 13);
    CHECK(steps(std::vector<std::string>(100, std::string(100, '.'))) == 198);
}
