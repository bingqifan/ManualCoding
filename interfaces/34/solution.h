// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <condition_variable>
#include <mutex>

class Gate {
public:
    Gate();
    void wait();
    void open();

private:
    std::mutex mutex_;
    std::condition_variable changed_;
    bool open_;
};
