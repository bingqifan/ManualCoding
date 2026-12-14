// Created by Fanbingqi at 2026-12-14T11:48:39+08:00
// Thread pool / 固定线程池
// 线程池使用正数个固定工作线程。submit 返回结果或异常的 future。stop 和析构均排空任务并回收线程，重复 stop 安全。停止后 submit 抛出 std::runtime_error。
// class ThreadPool { public: explicit ThreadPool(std::size_t workers); std::future<int> submit(std::function<int()>); void stop(); };
#include "check.hpp"

int main() {
    ThreadPool pool(2);
    std::promise<void> release, both;
    auto gate = release.get_future().share();
    std::atomic<int> active{0};
    auto task = [&] {
        if (++active == 2) both.set_value();
        gate.wait();
        return 3;
    };
    auto a = pool.submit(task);
    auto b = pool.submit(task);
    both.get_future().wait();
    auto c = pool.submit([] { return 4; });
    CHECK(c.wait_for(std::chrono::milliseconds(50)) == std::future_status::timeout);
    release.set_value();
    CHECK(a.get() == 3 && b.get() == 3 && c.get() == 4);
    auto bad = pool.submit([]() -> int { throw std::logic_error("task"); });
    bool caught = false;
    try { (void)bad.get(); } catch (const std::logic_error&) { caught = true; }
    CHECK(caught);
    std::atomic<int> runs{0};
    for (int i = 0; i < 500; ++i) pool.submit([&] { return ++runs; });
    pool.stop();
    CHECK(runs == 500);
    pool.stop();
    bool rejected = false;
    try { pool.submit([] { return 0; }); }
    catch (const std::runtime_error&) { rejected = true; }
    CHECK(rejected);
    std::future<int> final;
    {
        ThreadPool one(1);
        final = one.submit([] { return 19; });
    }
    CHECK(final.get() == 19);
}
