#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <time.h>
#include <mpi.h>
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


int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    srand(time(NULL) + rank);

    int numItems, capacity;
    std::vector<int> weights, values;
    int populationSize, generations;
    double mutationRate, crossoverRate, reproductionRate;
    timespec start, end;

    readInputFromFile("../input/input.txt", numItems, capacity, weights, values, 
        populationSize, generations, mutationRate, crossoverRate, reproductionRate);

    clock_gettime(CLOCK_MONOTONIC, &start);

    // Initialize population
    int localPopSize = populationSize / size;
    std::vector<Chromosome> population(localPopSize);
    initializePopulation(population, numItems);

    // GA loop
    for (int i = 0; i < generations; i++) {
        evolvePopulation(population, weights, values, capacity, mutationRate, crossoverRate, reproductionRate);
    }

    if (rank == 0) {
        std::vector<int> allFitness(size);
        MPI_Gather(&bestChromosome.fitness, 1, MPI_INT, allFitness.data(), 1, MPI_INT, 0, MPI_COMM_WORLD);
        int bestFitness = *std::max_element(allFitness.begin(), allFitness.end());

        clock_gettime(CLOCK_MONOTONIC, &end);
        double elapsed = end.tv_sec - start.tv_sec + (end.tv_nsec - start.tv_nsec) / 1e9;

        // Print results
        std::cout << "Best solution found:\n";
        std::cout << "Value = " << bestFitness << "\n";
        std::cout << "Time elapsed: " << elapsed << " seconds\n";
    } else {
        MPI_Gather(&bestChromosome.fitness, 1, MPI_INT, NULL, 1, MPI_INT, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
