// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

class ThreadPool {
public:
    explicit ThreadPool(std::size_t workers);
    std::future<int> submit(std::function<int()>);
    void stop();
    ~ThreadPool();

private:
    std::mutex mutex_;
    std::condition_variable changed_;
    std::queue<std::packaged_task<int()>> tasks_;
    bool stopping_;
    std::vector<std::thread> workers_;
};
