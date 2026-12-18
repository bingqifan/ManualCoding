// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <functional>
#include <mutex>

class Store {
public:
    Store();
    void update(std::function<void(int)> after);

private:
    std::mutex mutex_;
    int value_;
};
