// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <atomic>

class InitFlag {
public:
    InitFlag();
    bool tryInit();

private:
    std::atomic<bool> initialized_;
};
