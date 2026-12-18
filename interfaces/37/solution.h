// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <functional>
#include <mutex>

class Initializer {
public:
    void run(std::function<void()> init);

private:
    std::once_flag flag_;
};
