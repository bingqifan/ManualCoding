// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <queue>

class BlockingQueue {
public:
    explicit BlockingQueue(std::size_t capacity);
    bool push(int);
    std::optional<int> pop();
    void close();

private:
    std::size_t capacity_;
    std::mutex mutex_;
    std::condition_variable readable_;
    std::condition_variable writable_;
    std::queue<int> items_;
    bool closed_;
};
