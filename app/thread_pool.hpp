#pragma once

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <utility>
#include <vector>

// A fixed number of worker threads processing submitted tasks
class ThreadPool {
  public:
    explicit ThreadPool(const std::size_t workers) {
        workers_.reserve(workers);
        for (auto worker = std::size_t{0}; worker < workers; ++worker) {
            workers_.emplace_back([this] { work(); });
        }
    }

    ThreadPool(const ThreadPool&)                    = delete;
    auto operator=(const ThreadPool&) -> ThreadPool& = delete;
    ThreadPool(ThreadPool&&)                         = delete;
    auto operator=(ThreadPool&&) -> ThreadPool&      = delete;

    ~ThreadPool() {
        {
            const auto lock = std::scoped_lock{mutex_};
            stopping_       = true;
        }
        ready_.notify_all();
    }

    auto submit(std::function<void()> task) -> void {
        {
            const auto lock = std::scoped_lock{mutex_};
            tasks_.push(std::move(task));
        }
        ready_.notify_one();
    }

    // Blocks until every submitted task is done
    auto wait() -> void {
        auto lock = std::unique_lock{mutex_};
        idle_.wait(lock, [this] { return tasks_.empty() and active_ == 0; });
    }

  private:
    // The next task to run, or nothing once the pool is stopping and drained
    auto take() -> std::optional<std::function<void()>> {
        auto lock = std::unique_lock{mutex_};
        ready_.wait(lock, [this] { return stopping_ or not tasks_.empty(); });
        if (stopping_ and tasks_.empty()) { return std::nullopt; }
        auto task = std::move(tasks_.front());
        tasks_.pop();
        ++active_;
        return task;
    }

    auto work() -> void {
        while (true) {
            auto task = take();
            if (not task) { return; }
            (*task)();
            {
                const auto lock = std::scoped_lock{mutex_};
                --active_;
                if (tasks_.empty() and active_ == 0) { idle_.notify_all(); }
            }
        }
    }

    std::queue<std::function<void()>> tasks_;
    std::mutex                        mutex_;
    std::condition_variable           ready_;
    std::condition_variable           idle_;
    std::size_t                       active_   = 0;
    bool                              stopping_ = false;
    // Declared last so its threads join before the state they use is destroyed
    std::vector<std::jthread>         workers_;
};
