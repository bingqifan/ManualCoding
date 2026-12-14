// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// Game states / 枚举状态
// 游戏只允许 Waiting 到 Running 和 Running 到 Finished。函数在成功时更新状态，其他情况保留原状态并返回 false。
// enum class State { Waiting, Running, Finished }; bool transition(State&, State);
#include "check.hpp"

int main() {
    using S = State;
    for (auto from : {S::Waiting, S::Running, S::Finished}) {
        for (auto to : {S::Waiting, S::Running, S::Finished}) {
            auto state = from;
            bool valid = (from == S::Waiting && to == S::Running) ||
                         (from == S::Running && to == S::Finished);
            CHECK(transition(state, to) == valid);
            CHECK(state == (valid ? to : from));
        }
    }
}
