#pragma once

enum class SchedulingPolicy {
    ContiguousBlocks,
    CyclicRows
};

// Computes the Mandelbrot image rows [startRow, startRow + totalRows).
void mandelbrotSerial(float x0, float y0, float x1, float y1,
                      int width, int height,
                      int startRow, int totalRows,
                      int maxIterations, int output[]);

// Computes the full image using numThreads worker threads.
// ContiguousBlocks is the initial decomposition from the assignment.
// CyclicRows is the improved static work distribution.
// threadTimes[t] receives the elapsed worker time for thread t.
void mandelbrotThread(int numThreads,
                      float x0, float y0, float x1, float y1,
                      int width, int height, int maxIterations,
                      int output[], double threadTimes[],
                      SchedulingPolicy policy);
