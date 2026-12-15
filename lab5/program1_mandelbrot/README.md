# CS149 Assignment 1 — Program 1: Parallel Mandelbrot Generation

## Purpose

This project implements Program 1 from Stanford CS149 Assignment 1. It compares a sequential Mandelbrot renderer with a renderer using C++ `std::thread`, then studies how execution time depends on problem size, thread count, and work distribution.

## Files

- `main.cpp` — runs experiments, verifies the output, saves PPM images, and writes `results.csv`.
- `mandelbrotSerial.cpp` — reference sequential renderer; it computes a selected interval of image rows.
- `mandelbrotThread.cpp` — parallel renderer, thread workers, two row-distribution policies, and worker timing.
- `mandelbrot.h` — shared declarations.
- `REPORT_TEMPLATE.md` — report structure in Russian. Fill it using measurements from your own computer.

## Parallelization and the two approaches

The project implements both approaches required by Program 1:

1. **`blocks` — contiguous blocks.** The image is divided into consecutive row ranges. Each worker calculates one continuous part of the image. This is the initial decomposition for the experiment.
2. **`cyclic` — cyclic static distribution.** Thread `t` computes rows `t`, `t + T`, `t + 2T`, and so on, where `T` is the number of threads. This distributes work from different vertical regions across workers.

The second approach is intended to improve load balancing. The Mandelbrot calculation has uneven cost: some parts of the image require many more iterations than others. With contiguous blocks, one worker may receive a more expensive region than another. Cyclic row assignment spreads those regions across workers without synchronization between them.

The main thread also performs work as worker 0; the program creates `T - 1` additional `std::thread` objects. Every worker measures its execution time, and all created threads are joined before the program continues.

## Build and run in Visual Studio (Windows)

1. Open Visual Studio and choose **Create a new project**.
2. Select **Empty Project** under C++ and name it `Program1_Mandelbrot`.
3. Set the project location to a folder named `lab4/program1_mandelbrot` inside your local clone of `Parallel-Programming`.
4. In Solution Explorer, right-click **Source Files** → **Add** → **Existing Item** and select `main.cpp`, `mandelbrotSerial.cpp`, and `mandelbrotThread.cpp`.
5. Right-click **Header Files** → **Add** → **Existing Item** and select `mandelbrot.h`.
6. Open **Build** → **Configuration Manager** and choose `Release` and `x64`.
7. Right-click the project → **Properties** → **C/C++** → **Language** → set **C++ Language Standard** to **ISO C++17** (or newer).
8. Press `Ctrl+Shift+B` to build, then `Ctrl+F5` to run without the debugger.

No third-party libraries are required. The C++ standard library provides `std::thread`.

## Quick correctness check

Before starting the full experiment, set **Project Properties → Debugging → Command Arguments** to `--quick`, then run with `Ctrl+F5`. Quick mode tests both distribution policies with a 400×300 image. It should finish quickly and all values in the `Correct` column should be `YES`.

Remove `--quick` from Command Arguments and run again to collect the full experimental data.

## Full experiment

The full run includes:

- four problem sizes for view 1: 400×300, 800×600, 1200×900, and 1600×1200;
- an additional run for view 2 at 1600×1200;
- thread counts 2, 3, 4, 5, 6, 7, 8, and 16;
- both `blocks` and `cyclic` distributions;
- three repetitions per measurement; the minimum measured time is retained.

For every configuration, the program compares the parallel image against the sequential reference. If any result differs, execution stops with an error. This check is important: a faster program is not acceptable if it computes a different image.

The console reports total parallel time, speedup, and the maximum worker-thread time. The program writes all measurements to `results.csv`. Its columns are:

- `view`, `width`, `height`, `pixels` — image and workload size;
- `distribution` — `blocks` or `cyclic`;
- `threads` — number of worker threads including the main thread;
- `serial_ms`, `time_ms` — sequential and parallel execution time;
- `speedup` — `serial_ms / time_ms`;
- `max_worker_ms` — time of the slowest worker;
- `correct` — correctness check.

The PPM images for the sequential version and the eight-thread cyclic version are saved for both views at 1600×1200. They can be opened in an image viewer that supports PPM or converted to PNG for the report.

## Experimental report

Run the project in `Release | x64`, not `Debug`, because debug builds distort performance measurements. Close other CPU-heavy programs during testing. Record:

- CPU model;
- number of physical and logical cores (Windows Task Manager → Performance → CPU);
- the data from `results.csv`;
- a graph of speedup against thread count for view 1 at 1600×1200, comparing `blocks` and `cyclic`;
- a graph of execution time against number of pixels for selected fixed thread counts;
- a comparison of the worker times to discuss load balancing;
- whether 16 threads are faster than 8 on your computer;
- screenshots of the console output and rendered image.

Speedup is calculated as:

`Speedup = sequential time / parallel time`

Do not use timings from another computer as your own results. Performance depends on the processor, operating system, compiler, and background load. Re-run the experiment if the results vary substantially.

## Source

Based on Stanford CS149 Assignment 1, Program 1. The original assignment and starter code are available at <https://github.com/stanford-cs149/asst1>.
