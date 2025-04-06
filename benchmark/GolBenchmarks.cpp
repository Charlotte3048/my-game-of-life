#include "GolGrid.h"
#include "GameOfLife.h"
#include <chrono>
#include <iostream>
#include <omp.h>
#include <string>
#include <vector>
#include <sstream>

class BenchmarkData
{
public:
    BenchmarkData(std::string benchmarkName, unsigned int threads)
        : name(benchmarkName), numThreads(threads)
    {
    }
    double time;
    std::string name;
    unsigned int numThreads;
    std::string info;

    void start()
    {
        t1 = std::chrono::high_resolution_clock::now();
    }

    void finish()
    {
        std::chrono::high_resolution_clock::time_point t2 =
            std::chrono::high_resolution_clock::now();
        time = (t2 - t1).count() / 1e9;
    }

    std::chrono::high_resolution_clock::time_point t1;
};

inline void parseThreads(std::vector<unsigned int> &threads,
                         const std::string &input)
{
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ','))
    {

        if (std::stol(token) < 0)
            throw std::invalid_argument(
                "Negative argument in --numthreads option: " + token);
        try
        {
            threads.push_back(std::stoul(token));
        }
        catch (...)
        {
        }
    }
}

std::ostream &operator<<(std::ostream &os, const BenchmarkData &b)
{
    std::cout << "Benchmarking " << b.name << " with " << b.numThreads
              << " threads." << std::endl;
    std::cout << "Time = " << b.time << std::endl;
    std::cout << "Info: " << b.info << std::endl;
    return os;
}

int main(int argc, char **argv)
{
    std::vector<unsigned int> numThreads = {1}; // Default to single thread

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--numthreads" || arg == "-n" && (i + 1 < argc))
        {
            numThreads.clear();
            parseThreads(numThreads, argv[i + 1]);
            ++i;
        }
    }

    std::cout << "Running benchmarks with the following numbers of threads: ";
    for (unsigned int t : numThreads)
    {
        std::cout << t << " ";
    }
    std::cout << std::endl;

    // Benchmark settings
    const size_t rows = 1000;           // Large grid: 1000x1000
    const size_t cols = 1000;
    const size_t numAliveCells = 200000; // 20% of cells alive
    const unsigned int seed = 42;       // Fixed seed for reproducibility
    const int generations = 100;        // Number of generations to simulate

    // Run benchmarks for each thread count
    for (unsigned int threads : numThreads)
    {
        // Initialize the Game of Life with a random grid
        gol::Grid grid(rows, cols, numAliveCells, seed);
        gol::GameOfLife game(std::move(grid));

        // Set the number of threads for OpenMP
        omp_set_num_threads(threads);

        // Create a benchmark instance
        BenchmarkData benchmark("GameOfLife takeStep", threads);
        benchmark.info = "Grid size: " + std::to_string(rows) + "x" +
                         std::to_string(cols) + ", Generations: " +
                         std::to_string(generations) +
                         ", Initial alive cells: " + std::to_string(numAliveCells);

        // Run the benchmark
        benchmark.start();
        for (int g = 0; g < generations; ++g)
        {
            game.takeStep();
        }
        benchmark.finish();

        // Output the results
        std::cout << benchmark;
    }

    return 0;
}