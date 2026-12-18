// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <cstddef>
#include <memory>

class Buffer {
public:
    explicit Buffer(std::size_t);
    std::size_t size() const;
    unsigned char* data();
    Buffer(Buffer&&);
    Buffer& operator=(Buffer&&);

private:
    std::size_t size_;
    std::unique_ptr<unsigned char[]> data_;
};
