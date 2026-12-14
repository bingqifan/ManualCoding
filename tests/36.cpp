// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Shared mutex / 多读单写缓存
// 缓存使用 shared_mutex。put 独占更新，get 共享读取并返回值副本或空值。
// class SharedCache { public: void put(int key, int value); std::optional<int> get(int key) const; };
#include "check.hpp"

int main() {
    SharedCache cache;
    CHECK(!cache.get(1));
    cache.put(1, 0);
    practice::parallel(8, [&](int i) {
        for (int k = 1; k <= 2000; ++k) {
            if (i == 0) cache.put(1, k);
            else {
                auto x = cache.get(1);
                CHECK(x && *x >= 0 && *x <= 2000);
            }
        }
    });
    CHECK(cache.get(1) == 2000 && !cache.get(2));
}
