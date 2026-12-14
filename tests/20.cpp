// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// RAII / 文件资源
// FileHandle 用二进制读模式打开已有文件，失败时抛出 std::runtime_error。对象禁止复制，析构关闭文件。
// class FileHandle { public: explicit FileHandle(const char* path); std::FILE* get() const; ~FileHandle(); FileHandle(const FileHandle&) = delete; FileHandle& operator=(const FileHandle&) = delete; };
#include "check.hpp"
#include <cerrno>
#include <fcntl.h>
int main() {
    static_assert(!std::is_copy_constructible_v<FileHandle>);
    static_assert(!std::is_copy_assignable_v<FileHandle>);
    bool failed = false;
    try { FileHandle missing("missing.bin"); }
    catch (const std::runtime_error&) { failed = true; }
    CHECK(failed);
    auto file = std::fopen("input.bin", "wb");
    CHECK(file && std::fputc('A', file) == 'A');
    CHECK(std::fclose(file) == 0);
    int fd;
    {
        FileHandle h("input.bin");
        CHECK(h.get() && std::fgetc(h.get()) == 'A');
        fd = fileno(h.get());
        CHECK(fd >= 0);
    }
    errno = 0;
    CHECK(fcntl(fd, F_GETFD) == -1 && errno == EBADF);
}
