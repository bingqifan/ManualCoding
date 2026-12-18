// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <cstddef>
#include <optional>
#include <vector>

class RingBuffer {
public:
    explicit RingBuffer(std::size_t);
    bool write(unsigned char);
    std::optional<unsigned char> read();
    bool empty() const;
    bool full() const;

private:
    std::vector<unsigned char> bytes_;
    std::size_t head_;
    std::size_t size_;
};
