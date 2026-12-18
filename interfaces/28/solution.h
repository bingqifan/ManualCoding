// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <mutex>

class Counter {
public:
    Counter();
    void increment();
    int value() const;

private:
    mutable std::mutex mutex_;
    int value_;
};
