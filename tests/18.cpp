// Created by Fanbingqi at 2026-12-14T11:46:42+08:00
// LRU cache / 最近最少使用缓存
// 缓存使用 list 和 unordered_map。命中和更新均刷新使用顺序，未命中返回空值，容量为零时缓存始终为空。
// class LRUCache { public: explicit LRUCache(std::size_t capacity); void put(int key, int value); std::optional<int> get(int key); };
#include "check.hpp"

int main() {
    LRUCache zero(0);
    zero.put(1, 1);
    CHECK(!zero.get(1));
    LRUCache cache(2);
    cache.put(1, -1);
    cache.put(2, 20);
    CHECK(cache.get(1) == -1);
    cache.put(3, 30);
    CHECK(!cache.get(2));
    cache.put(1, 10);
    cache.put(4, 40);
    CHECK(!cache.get(3));
    CHECK(cache.get(1) == 10 && cache.get(4) == 40);
}
