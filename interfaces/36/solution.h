// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <optional>
#include <shared_mutex>
#include <unordered_map>

class SharedCache {
public:
    void put(int key, int value);
    std::optional<int> get(int key) const;

private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<int, int> entries_;
};
