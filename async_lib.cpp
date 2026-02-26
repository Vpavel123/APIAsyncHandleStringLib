#include "async_lib.h"
#include <memory>
#include "AsyncProcessor.h"

static std::unique_ptr<AsyncProcessor> g_processor;
void Init(size_t workerCount) {
    g_processor = std::make_unique<AsyncProcessor>(workerCount);
}

uint64_t SubmitTask(const char* str) {
    return g_processor->submit(str);
}

bool GetResult(uint64_t id, char* buffer, size_t bufferSize) {
    return g_processor->getResult(id, buffer, bufferSize);
}

void Shutdown() {
    g_processor.reset();
}