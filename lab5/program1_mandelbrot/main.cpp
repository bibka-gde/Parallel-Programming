#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "mandelbrot.h"

namespace {
constexpr int MAX_ITERATIONS = 256;
constexpr int REPEATS = 3;
const std::array<int, 8> THREAD_COUNTS = {2, 3, 4, 5, 6, 7, 8, 16};
using Clock = std::chrono::steady_clock;

struct View {
    const char* name;
    float x0, y0, x1, y1;
};

struct ImageSize {
    int width;
    int height;
};

struct Measurement {
    double seconds = 0.0;
    double maxThreadSeconds = 0.0;
    bool correct = false;
};

double elapsedSeconds(Clock::time_point start, Clock::time_point finish) {
    return std::chrono::duration<double>(finish - start).count();
}

void computeSerial(const View& view, const ImageSize& size, std::vector<int>& image) {
    mandelbrotSerial(view.x0, view.y0, view.x1, view.y1,
                     size.width, size.height, 0, size.height,
                     MAX_ITERATIONS, image.data());
}

double measureSerial(const View& view, const ImageSize& size,
                     std::vector<int>& image) {
    double best = 1.0e100;
    for (int repeat = 0; repeat < REPEATS; ++repeat) {
        const auto start = Clock::now();
        computeSerial(view, size, image);
        const auto finish = Clock::now();
        best = std::min(best, elapsedSeconds(start, finish));
    }
    return best;
}

Measurement measureParallel(const View& view, const ImageSize& size,
                            int threadCount, const std::vector<int>& serialImage,
                            std::vector<int>& parallelImage, SchedulingPolicy policy) {
    Measurement best;
    best.seconds = 1.0e100;

    for (int repeat = 0; repeat < REPEATS; ++repeat) {
        std::vector<double> threadTimes(threadCount, 0.0);
        const auto start = Clock::now();
        mandelbrotThread(threadCount, view.x0, view.y0, view.x1, view.y1,
                         size.width, size.height, MAX_ITERATIONS,
                         parallelImage.data(), threadTimes.data(), policy);
        const auto finish = Clock::now();
        const double current = elapsedSeconds(start, finish);

        if (current < best.seconds) {
            best.seconds = current;
            best.maxThreadSeconds = *std::max_element(threadTimes.begin(), threadTimes.end());
            best.correct = (parallelImage == serialImage);
        }
    }
    return best;
}

void writePpm(const std::string& filename, const std::vector<int>& data,
              const ImageSize& size) {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Could not create image file: " << filename << '\n';
        return;
    }

    file << "P3\n" << size.width << ' ' << size.height << "\n255\n";
    for (int value : data) {
        const int intensity = static_cast<int>(255.0 * value / MAX_ITERATIONS);
        file << intensity << ' ' << intensity << ' ' << intensity << '\n';
    }
}

void runExperiment(const View& view, const ImageSize& size,
                   std::ofstream& csv) {
    std::cout << "\n=== " << view.name << ", " << size.width << 'x'
              << size.height << " (" << size.width * size.height
              << " pixels) ===\n";

    std::vector<int> serialImage(size.width * size.height);
    std::vector<int> parallelImage(size.width * size.height);

    const double serialSeconds = measureSerial(view, size, serialImage);
    std::cout << "Sequential time (best of " << REPEATS << "): "
              << serialSeconds * 1000.0 << " ms\n";

    const SchedulingPolicy policies[] = {
        SchedulingPolicy::ContiguousBlocks,
        SchedulingPolicy::CyclicRows
    };
    const char* policyNames[] = {"blocks", "cyclic"};

    for (int policyIndex = 0; policyIndex < 2; ++policyIndex) {
        const SchedulingPolicy policy = policies[policyIndex];
        std::cout << "\nDistribution: " << policyNames[policyIndex] << '\n';
        std::cout << "Threads | Time (ms) | Speedup | Correct | Max worker time (ms)\n";
        std::cout << "---------------------------------------------------------------\n";

        for (int threadCount : THREAD_COUNTS) {
            const Measurement result = measureParallel(view, size, threadCount,
                                                        serialImage, parallelImage, policy);
            const double speedup = serialSeconds / result.seconds;

            std::cout << std::setw(7) << threadCount << " | "
                      << std::setw(9) << result.seconds * 1000.0 << " | "
                      << std::setw(7) << speedup << "x | "
                      << std::setw(7) << (result.correct ? "YES" : "NO") << " | "
                      << std::setw(20) << result.maxThreadSeconds * 1000.0 << '\n';

            csv << view.name << ',' << size.width << ',' << size.height << ','
                << (size.width * size.height) << ',' << policyNames[policyIndex] << ','
                << threadCount << ',' << serialSeconds * 1000.0 << ','
                << result.seconds * 1000.0 << ',' << speedup << ','
                << result.maxThreadSeconds * 1000.0 << ','
                << (result.correct ? "YES" : "NO") << '\n';

            if (!result.correct) {
                std::cerr << "ERROR: parallel output differs from sequential output.\n";
                std::exit(1);
            }

            // Save preview images from the improved cyclic policy at 8 threads.
            if (policy == SchedulingPolicy::CyclicRows &&
                size.width == 1600 && size.height == 1200 && threadCount == 8) {
                writePpm(std::string("mandelbrot-") + view.name + "-serial.ppm",
                         serialImage, size);
                writePpm(std::string("mandelbrot-") + view.name + "-8threads.ppm",
                         parallelImage, size);
            }
        }
    }
}
} // namespace

int main(int argc, char* argv[]) {
    const bool quickMode = (argc > 1 && std::string(argv[1]) == "--quick");
    std::cout << "Stanford CS149 - Assignment 1, Program 1\n";
    std::cout << "Parallel Mandelbrot generation using C++ std::thread\n";
    std::cout << "Maximum iterations: " << MAX_ITERATIONS
              << "; repetitions per measurement: " << REPEATS << "\n";
    std::cout << "Timings use the best result from repeated runs.\n";

    const ImageSize sizes[] = {
        {400, 300},
        {800, 600},
        {1200, 900},
        {1600, 1200}
    };

    const View views[] = {
        {"view1", -2.0f, -1.0f, 1.0f, 1.0f},
        {"view2", -2.0f * 0.015f - 0.986f,
                  -1.0f * 0.015f + 0.30f,
                   1.0f * 0.015f - 0.986f,
                   1.0f * 0.015f + 0.30f}
    };

    std::ofstream csv("results.csv");
    if (!csv) {
        std::cerr << "Could not create results.csv\n";
        return 1;
    }
    csv << "view,width,height,pixels,distribution,threads,serial_ms,time_ms,speedup,max_worker_ms,correct\n";
    csv << std::setprecision(8);

    if (quickMode) {
        std::cout << "Quick test mode: one view and the smallest image size.\n";
        runExperiment(views[0], sizes[0], csv);
    } else {
        // Study problem volume for view 1. Also measure view 2 at the largest
        // size, as suggested by the original Stanford assignment.
        for (const ImageSize& size : sizes) {
            runExperiment(views[0], size, csv);
        }
        runExperiment(views[1], sizes[3], csv);
    }

    std::cout << "\nFinished. CSV results and PPM images are in the working directory.\n";
    std::cout << "Record your CPU model and logical processor count for the report.\n";
    return 0;
}
