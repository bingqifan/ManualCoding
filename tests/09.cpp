// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Leaderboard / 排行榜
// 函数用 map 保存编号和分数，后写的分数覆盖旧值。返回结果按编号升序排列。
// using Scores = std::vector<std::pair<int,int>>; Scores leaderboard(const Scores&);
#include "check.hpp"

int main() {
    CHECK(leaderboard({}).empty());
    CHECK(leaderboard({{9, 1}, {2, 100}, {3, -1}, {2, 0}}) ==
          Scores{{2, 0}, {3, -1}, {9, 1}});
}
