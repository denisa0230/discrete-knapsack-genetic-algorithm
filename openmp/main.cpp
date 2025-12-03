#include <fstream>
#include <time.h>
#include "genetic_algorithm.h"

Chromosome bestChromosome;  // Best chromosome found
int num_threads;            // Number of threads
unsigned int* seed;         // Array to hold random seeds for each thread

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
    num_threads = std::atoi(std::getenv("OMP_NUM_THREADS"));
    seed = new unsigned int[num_threads];

    int numItems, capacity;
    std::vector<int> weights, values;
    int populationSize, generations;
    double mutationRate, crossoverRate, reproductionRate;
    timespec start, end;

    readInputFromFile("../input/input.txt", numItems, capacity, weights, values, 
        populationSize, generations, mutationRate, crossoverRate, reproductionRate);

    clock_gettime(CLOCK_MONOTONIC, &start);

    // Initialize population
    std::vector<Chromosome> population(populationSize);
    initializePopulation(population, numItems);

    srand(time(NULL));
    for (int i = 0; i < num_threads; i++) {
        seed[i] = rand();
    }

    // GA loop
    for (int i = 0; i < generations; i++) {
        evolvePopulation(population, weights, values, capacity, mutationRate, crossoverRate, reproductionRate);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = end.tv_sec - start.tv_sec + (end.tv_nsec - start.tv_nsec) / 1e9;

    // Print results
    std::cout << "Best solution found:\n";
    std::cout << "Value = " << bestChromosome.fitness << "\n";
    std::cout << "Time elapsed: " << elapsed << " seconds\n";

    return 0;
}
