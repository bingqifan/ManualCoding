// Created by Fanbingqi at 2026-12-14T11:49:46+08:00
#include "solution.h"
long long sum(const std::vector<int>& v) {
    long sum = 0;
    for(auto item : v) {
        sum += item;
    }
    return sum;
}