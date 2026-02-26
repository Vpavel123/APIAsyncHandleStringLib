#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>
#include "async_lib.h"

const int X = 5;

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: app <num_threads>\n";
        return 1;
    }

    int N = std::stoi(argv[1]);
    std::cout << "N = " << N << "\n";
    Init(3);

    std::vector<std::thread> clientThreads;
    std::vector<std::string> finalResults;
    std::mutex resultMutex;

    for (int i = 0; i < N; ++i)
    {
        clientThreads.emplace_back([&, i]()
            {
                std::vector<uint64_t> ids;
                for (int j = 0; j < X; ++j)
                {
                    std::string text = "HeLLo_ WorlD" + std::to_string(i) + "_" + std::to_string(j);
                    uint64_t id = SubmitTask(text.c_str());
                    ids.push_back(id);
                }

                for (auto id : ids)
                {
                    char buffer[256];

                    while (!GetResult(id, buffer, sizeof(buffer)))
                    {
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    }

                    std::lock_guard<std::mutex> lock(resultMutex);
                    finalResults.emplace_back(buffer);
                }
            });
    }

    for (auto& t : clientThreads)
        t.join();

    Shutdown();

    std::cout << "\nFinal results:\n";
    for (const auto& r : finalResults)
        std::cout << r << "\n";

    return 0;
}