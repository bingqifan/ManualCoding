// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Encapsulation / 类与封装
// Player 封装编号和分数，调用者可读取两者并修改分数。
// class Player { public: Player(int id, int score); int id() const; int score() const; void setScore(int); };
#include "check.hpp"

int main() {
    Player a(1, 10);
    const Player b(2, 10);
    CHECK(a.id() == 1 && a.score() == 10);
    a.setScore(-3);
    CHECK(a.id() == 1 && a.score() == -3);
    CHECK(b.id() == 2 && b.score() == 10);
}
