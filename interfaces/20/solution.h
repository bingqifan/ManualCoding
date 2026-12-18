// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <cstdio>

class FileHandle {
public:
    explicit FileHandle(const char* path);
    std::FILE* get() const;
    ~FileHandle();
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;

private:
    std::FILE* file_;
};
