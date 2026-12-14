// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Shared ownership / 共同持有
// 函数创建两个 Owner 对象，二者共享同一个指定编号的 Player，最后一个持有者释放时对象销毁。
// struct Player { int id; }; struct Owner { std::shared_ptr<Player> player; }; std::pair<Owner, Owner> owners(int id);
#include "check.hpp"

int main() {
    auto pair = owners(7);
    auto& a = pair.first.player;
    auto& b = pair.second.player;
    CHECK(a && a == b && a->id == 7);
    std::weak_ptr<Player> watch = a;
    CHECK(watch.use_count() == 2);
    a.reset();
    CHECK(watch.use_count() == 1 && b->id == 7);
    b.reset();
    CHECK(watch.expired());
}
