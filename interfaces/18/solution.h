// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <cstddef>
#include <list>
#include <optional>
#include <unordered_map>
#include <utility>

class LRUCache {
public:
    explicit LRUCache(std::size_t capacity);
    void put(int key, int value);
    std::optional<int> get(int key);

private:
    std::size_t capacity_;
    std::list<std::pair<int, int>> entries_;
    std::unordered_map<int, decltype(entries_)::iterator> index_;
};
