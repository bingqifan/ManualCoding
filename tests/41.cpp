// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Packet framing / 长度前缀解析
// 每帧以两个大端字节标明载荷长度，合法范围为 1 至 1024。feed 保留残片并返回本次收齐的全部载荷。非法长度触发 std::length_error，解析器清空状态。
// class Parser { public: std::vector<std::string> feed(std::string_view bytes); };
#include "check.hpp"

int main() {
    using namespace std::string_view_literals;
    using Frames = std::vector<std::string>;
    Parser p;
    CHECK(p.feed(""sv).empty());
    CHECK(p.feed("\0"sv).empty());
    CHECK(p.feed("\x03" "ab"sv).empty());
    CHECK(p.feed("c\0\x01" "x\0\x02"sv) == Frames{"abc", "x"});
    CHECK(p.feed("\0z"sv) == Frames{std::string("\0z", 2)});
    std::string payload(1024, 'a');
    CHECK(p.feed(std::string("\x04\0", 2) + payload) == Frames{payload});
    for (auto invalid : {"\0\0"sv, "\x04\x01"sv, "\xff\xff"sv}) {
        bool caught = false;
        try { p.feed(invalid); }
        catch (const std::length_error&) { caught = true; }
        CHECK(caught);
        CHECK(p.feed("\0\x01" "z"sv) == Frames{"z"});
    }
}
