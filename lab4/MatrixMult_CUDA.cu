#include <cuda_runtime.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#define CUDA_CHECK(call) do { cudaError_t e = (call); if (e != cudaSuccess) { \
    std::cerr << "CUDA error: " << cudaGetErrorString(e) << " at " << __FILE__ << ":" << __LINE__ << '\n'; \
    std::exit(EXIT_FAILURE); } } while (0)

// Базовое CUDA-ядро: один поток вычисляет один элемент результирующей матрицы.
__global__ void multiplyNaive(const double* A, const double* B, double* C, int n) {
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    if (row < n && col < n) {
        double sum = 0.0;
        for (int k = 0; k < n; ++k) sum += A[row * n + k] * B[k * n + col];
        C[row * n + col] = sum;
    }
}

// CUDA-ядро с тайлингом: части матриц загружаются в shared memory.
template<int TILE>
__global__ void multiplyTiled(const double* A, const double* B, double* C, int n) {
    __shared__ double tileA[TILE][TILE];
    __shared__ double tileB[TILE][TILE];
    int row = blockIdx.y * TILE + threadIdx.y;
    int col = blockIdx.x * TILE + threadIdx.x;
    double sum = 0.0;
    int tiles = (n + TILE - 1) / TILE;
    for (int t = 0; t < tiles; ++t) {
        int aCol = t * TILE + threadIdx.x;
        int bRow = t * TILE + threadIdx.y;
        tileA[threadIdx.y][threadIdx.x] = (row < n && aCol < n) ? A[row * n + aCol] : 0.0;
        tileB[threadIdx.y][threadIdx.x] = (bRow < n && col < n) ? B[bRow * n + col] : 0.0;
        __syncthreads();
        #pragma unroll
        for (int k = 0; k < TILE; ++k) sum += tileA[threadIdx.y][k] * tileB[k][threadIdx.x];
        __syncthreads();
    }
    if (row < n && col < n) C[row * n + col] = sum;
}

static void readInput(const std::string& path, int& n, std::vector<double>& A, std::vector<double>& B) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Не удалось открыть " + path);
    in >> n;
    if (!in || n <= 0) throw std::runtime_error("Некорректный размер матрицы в Input.txt");
    A.resize(static_cast<size_t>(n) * n); B.resize(static_cast<size_t>(n) * n);
    for (double& x : A) if (!(in >> x)) throw std::runtime_error("Недостаточно данных матрицы A");
    for (double& x : B) if (!(in >> x)) throw std::runtime_error("Недостаточно данных матрицы B");
}

static double cpuMultiply(const std::vector<double>& A, const std::vector<double>& B,
                          std::vector<double>& C, int n) {
    auto start = std::chrono::steady_clock::now();
    // Тот же порядок циклов i-k-j, что и в лабораторной №1.
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k) {
            double a = A[static_cast<size_t>(i) * n + k];
            for (int j = 0; j < n; ++j) C[static_cast<size_t>(i) * n + j] += a * B[static_cast<size_t>(k) * n + j];
        }
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

static void saveMatrix(const std::string& path, const std::vector<double>& C, int n) {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Не удалось создать " + path);
    out << n << '\n' << std::setprecision(17);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) out << C[static_cast<size_t>(i) * n + j] << (j + 1 == n ? '\n' : ' ');
    }
}

static double benchmarkKernel(const double* dA, const double* dB, double* dC, int n,
                              int tile, bool tiled, int repetitions) {
    dim3 block(tile, tile);
    dim3 grid((n + tile - 1) / tile, (n + tile - 1) / tile);
    for (int i = 0; i < 2; ++i) {
        if (tiled) {
            if (tile == 8) multiplyTiled<8><<<grid, block>>>(dA, dB, dC, n);
            else if (tile == 16) multiplyTiled<16><<<grid, block>>>(dA, dB, dC, n);
            else multiplyTiled<32><<<grid, block>>>(dA, dB, dC, n);
        } else multiplyNaive<<<grid, block>>>(dA, dB, dC, n);
    }
    CUDA_CHECK(cudaGetLastError()); CUDA_CHECK(cudaDeviceSynchronize());
    cudaEvent_t start, stop; CUDA_CHECK(cudaEventCreate(&start)); CUDA_CHECK(cudaEventCreate(&stop));
    CUDA_CHECK(cudaEventRecord(start));
    for (int i = 0; i < repetitions; ++i) {
        if (tiled) {
            if (tile == 8) multiplyTiled<8><<<grid, block>>>(dA, dB, dC, n);
            else if (tile == 16) multiplyTiled<16><<<grid, block>>>(dA, dB, dC, n);
            else multiplyTiled<32><<<grid, block>>>(dA, dB, dC, n);
        } else multiplyNaive<<<grid, block>>>(dA, dB, dC, n);
    }
    CUDA_CHECK(cudaEventRecord(stop)); CUDA_CHECK(cudaEventSynchronize(stop)); CUDA_CHECK(cudaGetLastError());
    float elapsed = 0; CUDA_CHECK(cudaEventElapsedTime(&elapsed, start, stop));
    CUDA_CHECK(cudaEventDestroy(start)); CUDA_CHECK(cudaEventDestroy(stop));
    return elapsed / repetitions;
}

int main(int argc, char** argv) {
    try {
        std::string inputPath = argc > 1 ? argv[1] : "Input.txt";
        int n; std::vector<double> A, B;
        readInput(inputPath, n, A, B);
        int device = 0; cudaDeviceProp prop{}; CUDA_CHECK(cudaGetDeviceProperties(&prop, device));
        std::cout << "GPU: " << prop.name << "\nРазмер матриц: " << n << " x " << n << '\n';

        std::vector<double> cpuC(static_cast<size_t>(n) * n, 0.0);
        double cpuMs = cpuMultiply(A, B, cpuC, n);
        std::cout << "CPU (i-k-j): " << cpuMs << " ms\n";

        double *dA = nullptr, *dB = nullptr, *dC = nullptr;
        size_t bytes = static_cast<size_t>(n) * n * sizeof(double);
        CUDA_CHECK(cudaMalloc(reinterpret_cast<void**>(&dA), bytes)); CUDA_CHECK(cudaMalloc(reinterpret_cast<void**>(&dB), bytes)); CUDA_CHECK(cudaMalloc(reinterpret_cast<void**>(&dC), bytes));
        CUDA_CHECK(cudaMemcpy(dA, A.data(), bytes, cudaMemcpyHostToDevice));
        CUDA_CHECK(cudaMemcpy(dB, B.data(), bytes, cudaMemcpyHostToDevice));

        std::ofstream csv("results/results.csv", std::ios::app);
        if (!csv) throw std::runtime_error("Не удалось открыть results/results.csv");
        if (csv.tellp() == 0) csv << "N,kernel,block_x,block_y,gpu_ms,cpu_ms,speedup,gflops\n";
        const int tiles[] = {8, 16, 32};
        const int repetitions = 10;
        for (bool tiled : {false, true}) {
            for (int tile : tiles) {
                std::vector<double> result(static_cast<size_t>(n) * n);
                double gpuMs = benchmarkKernel(dA, dB, dC, n, tile, tiled, repetitions);
                CUDA_CHECK(cudaMemcpy(result.data(), dC, bytes, cudaMemcpyDeviceToHost));
                std::string kernel = tiled ? "tiled" : "naive";
                std::ostringstream name; name << "results/output_N" << n << '_' << kernel << '_' << tile << 'x' << tile << ".txt";
                saveMatrix(name.str(), result, n);
                double operations = 2.0 * n * n * n;
                double gflops = operations / (gpuMs * 1.0e6);
                csv << n << ',' << kernel << ',' << tile << ',' << tile << ',' << std::setprecision(10)
                    << gpuMs << ',' << cpuMs << ',' << cpuMs / gpuMs << ',' << gflops << '\n';
                csv.flush();
                std::cout << kernel << " block " << tile << 'x' << tile << ": " << gpuMs
                          << " ms, ускорение " << cpuMs / gpuMs << "x\n";
            }
        }
        CUDA_CHECK(cudaFree(dA)); CUDA_CHECK(cudaFree(dB)); CUDA_CHECK(cudaFree(dC));
        std::cout << "Результаты сохранены в results/.\n";
    } catch (const std::exception& e) { std::cerr << "Ошибка: " << e.what() << '\n'; return 1; }
    return 0;
}
