// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <string>
#include <string_view>
#include <vector>

class Parser {
public:
    std::vector<std::string> feed(std::string_view bytes);

private:
    std::string pending_;
};
