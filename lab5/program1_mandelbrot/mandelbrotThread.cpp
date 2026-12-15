#include <chrono>
#include <thread>
#include <vector>

#include "mandelbrot.h"

namespace {
using Clock = std::chrono::steady_clock;

struct WorkerArgs {
    float x0, y0, x1, y1;
    int width, height;
    int maxIterations;
    int* output;
    int threadId;
    int numThreads;
    double* threadTimes;
    SchedulingPolicy policy;
};

void workerThreadStart(const WorkerArgs* args) {
    const auto start = Clock::now();

    if (args->policy == SchedulingPolicy::ContiguousBlocks) {
        // Initial approach: each worker receives one consecutive block of rows.
        const int firstRow = args->threadId * args->height / args->numThreads;
        const int afterLastRow = (args->threadId + 1) * args->height / args->numThreads;
        mandelbrotSerial(args->x0, args->y0, args->x1, args->y1,
                         args->width, args->height,
                         firstRow, afterLastRow - firstRow,
                         args->maxIterations, args->output);
    } else {
        // Improved static cyclic distribution:
        // worker 0 processes rows 0, T, 2T, ...;
        // worker 1 processes rows 1, T+1, 2T+1, ...;
        // This spreads expensive and inexpensive parts of the fractal
        // across workers more evenly than one contiguous block per worker.
        for (int row = args->threadId; row < args->height; row += args->numThreads) {
            mandelbrotSerial(args->x0, args->y0, args->x1, args->y1,
                             args->width, args->height,
                             row, 1, args->maxIterations, args->output);
        }
    }

    const auto finish = Clock::now();
    args->threadTimes[args->threadId] =
        std::chrono::duration<double>(finish - start).count();
}
} // namespace

void mandelbrotThread(int numThreads,
                      float x0, float y0, float x1, float y1,
                      int width, int height, int maxIterations,
                      int output[], double threadTimes[],
                      SchedulingPolicy policy) {
    const int maxAllowedThreads = 32;
    if (numThreads < 1 || numThreads > maxAllowedThreads) {
        return;
    }

    std::vector<std::thread> workers;
    std::vector<WorkerArgs> args(numThreads);
    workers.reserve(numThreads > 0 ? numThreads - 1 : 0);

    for (int t = 0; t < numThreads; ++t) {
        args[t] = {x0, y0, x1, y1, width, height, maxIterations,
                   output, t, numThreads, threadTimes, policy};
    }

    // Create numThreads-1 std::threads. The main thread is worker 0,
    // following the organization of Stanford's starter implementation.
    for (int t = 1; t < numThreads; ++t) {
        workers.emplace_back(workerThreadStart, &args[t]);
    }

    workerThreadStart(&args[0]);

    for (std::thread& worker : workers) {
        worker.join();
    }
}
