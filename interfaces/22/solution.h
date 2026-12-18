// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <cstddef>

class IntArray {
public:
    explicit IntArray(std::size_t);
    std::size_t size() const;
    int& operator[](std::size_t);
    ~IntArray();
    IntArray(const IntArray&);
    IntArray& operator=(const IntArray&);

private:
    std::size_t size_;
    int* data_;
};
