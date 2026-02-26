#pragma once
#include "TaskQueue.h"

class Executor {
public:
    Executor(size_t workerCount,
        TaskQueue& queue,
        std::unordered_map<uint64_t, std::string>& results,
        std::mutex& resultMutex) : queue_(queue), results_(results), resultMutex_(resultMutex) {
            for (size_t i = 0; i < workerCount; ++i) {
                workers_.emplace_back(&Executor::workerLoop, this);
            }
    }

    ~Executor() {
        stop();
    }

    void stop() {
        queue_.stop();
        for (auto& t : workers_) {
            if (t.joinable())
                t.join();
        }
    }

private:
    void workerLoop() {
        while (true) {
            Task task;

            if (!queue_.pop(task)){
                return;
            }

            std::string result = toLower(task.input);
            {
                std::lock_guard<std::mutex> lock(resultMutex_);
                results_[task.id] = std::move(result);
            }
        }
    }

    std::string toLower(const std::string& s) {
        std::string res = s;
        std::transform(res.begin(), res.end(), res.begin(),
            [](unsigned char c) { return std::tolower(c); });
        return res;
    }

    TaskQueue& queue_;
    std::vector<std::thread> workers_;
    std::unordered_map<uint64_t, std::string>& results_;
    std::mutex& resultMutex_;
};