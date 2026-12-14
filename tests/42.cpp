// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Connection states / 连接状态机
// 初态为 Disconnected。Connect 使断开状态进入 Connected，Close 使已连接状态进入 Closing，Closed 使关闭中或已连接状态回到 Disconnected。非法事件返回 false 且保留状态。
// enum class State { Disconnected, Connected, Closing }; enum class Event { Connect, Close, Closed }; class Connection { public: State state() const; bool on(Event); };
#include "check.hpp"

int main() {
    using S = State;
    using E = Event;
    const S d = S::Disconnected, c = S::Connected, x = S::Closing;
    const S expected[3][3] = {{c,d,d}, {c,x,d}, {x,x,d}};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            Connection conn;
            CHECK(conn.state() == d);
            if (i >= 1) CHECK(conn.on(E::Connect));
            if (i == 2) CHECK(conn.on(E::Close));
            auto before = conn.state();
            CHECK(conn.on(static_cast<E>(j)) == (before != expected[i][j]));
            CHECK(conn.state() == expected[i][j]);
        }
    }
    Connection conn;
    for (int i = 0; i < 1000; ++i) {
        CHECK(conn.on(E::Connect) && conn.on(E::Close) && conn.on(E::Closed));
        CHECK(conn.state() == d);
    }
}
