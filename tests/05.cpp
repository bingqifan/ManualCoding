// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Lambda sorting / Lambda 排序
// 函数用 Lambda 原地排序，分数降序，同分时编号升序。
// struct Player { int id, score; }; void rankPlayers(std::vector<Player>&);
#include "check.hpp"

int main() {
    std::vector<Player> v;
    rankPlayers(v);
    CHECK(v.empty());
    v = {{9, 4}, {3, -1}, {5, 4}, {1, 0}, {2, 4}};
    rankPlayers(v);
    CHECK(v.size() == 5);
    CHECK(v[0].id == 2 && v[1].id == 5 && v[2].id == 9);
    CHECK(v[3].id == 1 && v[4].id == 3 && v[4].score == -1);
}
