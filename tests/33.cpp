// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Scoped lock / 双账户转账
// 函数用 scoped_lock 保护双向转账。余额不足、同一账户、非正金额均返回 false 并保留余额。测试金额均在 int 范围内。
// class Account { public: explicit Account(int); int balance() const; }; bool transfer(Account& from, Account& to, int amount);
#include "check.hpp"

int main() {
    Account a(50000), b(50000);
    CHECK(!transfer(a, a, 1));
    CHECK(!transfer(a, b, 50001) && !transfer(a, b, -1) && !transfer(a, b, 0));
    CHECK(transfer(a, b, 50000));
    CHECK(a.balance() == 0 && b.balance() == 100000);
    CHECK(transfer(b, a, 50000));
    practice::parallel(8, [&](int i) {
        for (int k = 0; k < 3000; ++k)
            CHECK(i % 2 ? transfer(a, b, 1) : transfer(b, a, 1));
    });
    CHECK(a.balance() == 50000 && b.balance() == 50000);
}
