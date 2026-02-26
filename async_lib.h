#pragma once
#include <cstdint>
#include <cstddef>

#ifdef _WIN32
#ifdef ASYNC_LIB_EXPORTS
#define API __declspec(dllexport)  
#else
#define API __declspec(dllimport) 
#endif
#else
#define API
#endif

#ifdef __cplusplus
extern "C" {
#endif

    API void Init(size_t workerCount);
    API uint64_t SubmitTask(const char* str);
    API bool GetResult(uint64_t id, char* buffer, size_t bufferSize);
    API void Shutdown();

#ifdef __cplusplus
}
#endif