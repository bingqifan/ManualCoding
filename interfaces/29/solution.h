// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <mutex>
#include <optional>
#include <unordered_map>

class ThreadSafeMap {
public:
    void insert(int key, int value);
    std::optional<int> find(int key) const;
    bool erase(int key);

private:
    mutable std::mutex mutex_;
    std::unordered_map<int, int> entries_;
};
