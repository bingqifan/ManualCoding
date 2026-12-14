// Created by Fanbingqi at 2026-12-14T11:45:43+08:00
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

// A worker may fail while another thread is blocked. Report before exiting.
#define CHECK(...) do { if (!(__VA_ARGS__)) { \
    std::cerr << __FILE__ << ":" << __LINE__ << ": failed: " #__VA_ARGS__ << std::endl; \
    std::_Exit(1); \
} } while (false)

namespace practice {
template<class Work>
void parallel(int n, Work work) {
    std::promise<void> ready;
    auto start = ready.get_future().share();
    std::vector<std::thread> workers;
    for (int i = 0; i < n; ++i)
        workers.emplace_back([&, i] { start.wait(); work(i); });
    ready.set_value();
    for (auto& worker : workers) worker.join();
}
} // namespace practice
