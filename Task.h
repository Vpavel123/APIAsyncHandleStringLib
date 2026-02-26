#pragma once
#include "async_lib.h"

#include <queue>
#include <unordered_map>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>
#include <algorithm>
#include <memory>

struct Task {
    uint64_t id;
    std::string input;
};