// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <atomic>

class AtomicCounter {
public:
    AtomicCounter();
    void increment();
    int value() const;

private:
    std::atomic<int> value_;
};
