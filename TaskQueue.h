#pragma once
#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include "Task.h"

class TaskQueue {
public:
    void push(Task task) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(std::move(task));
        cv_.notify_one();
    }

    bool pop(Task& task) {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&] {
            return !queue_.empty() || !running_;
            });

        if (!running_ && queue_.empty())
            return false;

        task = std::move(queue_.front());
        queue_.pop();
        return true;
    }

    void stop() {
        running_ = false;
        cv_.notify_all();
    }

private:
    std::queue<Task> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool running_ = true;
};
