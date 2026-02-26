#pragma once
#include "TaskQueue.h"
#include "Executor.h"

class AsyncProcessor {
public:
    AsyncProcessor(size_t workerCount)
        : executor_(workerCount, queue_, results_, resultMutex_)
    {
    }

    uint64_t submit(const char* str) {
        uint64_t id = idCounter_++;
        queue_.push({ id, str });
        return id;
    }

    bool getResult(uint64_t id, char* buffer, size_t bufferSize) {
        std::lock_guard<std::mutex> lock(resultMutex_);

        auto it = results_.find(id);
        if (it == results_.end())
            return false;

        if (it->second.size() + 1 > bufferSize)
            return false;

        std::copy(it->second.begin(), it->second.end(), buffer);
        buffer[it->second.size()] = '\0';

        results_.erase(it);
        return true;
    }

private:
    TaskQueue queue_;
    std::unordered_map<uint64_t, std::string> results_;
    std::mutex resultMutex_;
    std::atomic<uint64_t> idCounter_{ 1 };
    Executor executor_;
};