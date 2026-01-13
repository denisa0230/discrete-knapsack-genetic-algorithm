#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <time.h>
#include <omp.h>
#include "genetic_algorithm.h"

extern Chromosome bestChromosome;

void readInputFromFile(const std::string& filename,
                       int& numItems,
                       int& capacity,
                       std::vector<int>& weights,
                       std::vector<int>& values,
                       int& populationSize,
                       int& generations,
                       double& mutationRate,
                       double& crossoverRate,
                       double& reproductionRate)
{
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cerr << "Could not open input file: " << filename << "\n";
        return;
    }

    // Read item count and capacity
    fin >> numItems;
    fin >> capacity;

    weights.resize(numItems);
    values.resize(numItems);

    // Read weights
    for (int i = 0; i < numItems; i++)
        fin >> weights[i];

    // Read values
    for (int i = 0; i < numItems; i++)
        fin >> values[i];

    // GA parameters
    fin >> populationSize;
    fin >> generations;
    fin >> mutationRate;
    fin >> crossoverRate;
    fin >> reproductionRate;

    fin.close();
}


int main()
{
    srand(time(NULL));
    int num_threads = std::atoi(std::getenv("OMP_NUM_THREADS"));

    int numItems, capacity;
    std::vector<int> weights(numItems), values(numItems);
    int populationSize, generations;
    double mutationRate, crossoverRate, reproductionRate;
    timespec start, end;

    readInputFromFile("../input/input.txt", numItems, capacity, weights, values, 
        populationSize, generations, mutationRate, crossoverRate, reproductionRate);

    clock_gettime(CLOCK_MONOTONIC, &start);

    // Initialize population
    // std::vector<Chromosome> population(populationSize);
    // init(population, numItems);

    // GA loop
    std::vector<int> results(num_threads);
    #pragma omp parallel
    {
        std::vector<Chromosome> localPopulation(populationSize / num_threads);
        init(localPopulation, numItems);
        int t = omp_get_thread_num();
        for (int i = 0; i < generations; i++) {
            results[t] = evolvePopulation(localPopulation, weights, values, capacity, mutationRate, crossoverRate, reproductionRate);
        }
    }

    bestChromosome.fitness = results[0];
    for (int i = 1; i < results.size(); i++)
        if (results[i] > bestChromosome.fitness)
            bestChromosome.fitness = results[i];

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = end.tv_sec - start.tv_sec + (end.tv_nsec - start.tv_nsec) / 1e9;

    // Print results
    std::cout << "Best solution found:\n";
    std::cout << "Value = " << bestChromosome.fitness << "\n";
    std::cout << "Time elapsed: " << elapsed << " seconds\n";

    return 0;
}
