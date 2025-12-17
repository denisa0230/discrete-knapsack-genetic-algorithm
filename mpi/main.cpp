#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <time.h>
#include <mpi.h>
#include "worker.h"
#include "genetic_algorithm.h"

extern Chromosome bestChromosome;

bool isMain = false;
int numTasks;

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
    int rank;
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numTasks);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    srand(time(NULL));
    for (int i = 0; i < rank; i++)
        rand();
    srand(rand());
    numTasks--;

    if (rank == MASTER)
        isMain = true;
    else
        workerLoop();

    int numItems, capacity;
    std::vector<int> weights, values;
    int populationSize, generations;
    double mutationRate, crossoverRate, reproductionRate;
    timespec start, end;

    readInputFromFile("../input/input.txt", numItems, capacity, weights, values, 
        populationSize, generations, mutationRate, crossoverRate, reproductionRate);

    MPI_Bcast(&numItems, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
    MPI_Bcast(weights.data(), numItems, MPI_INT, MASTER, MPI_COMM_WORLD);
    MPI_Bcast(values.data(), numItems, MPI_INT, MASTER, MPI_COMM_WORLD);
    MPI_Bcast(&populationSize, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
    MPI_Bcast(&capacity, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
    MPI_Bcast(&mutationRate, 1, MPI_DOUBLE, MASTER, MPI_COMM_WORLD);
    MPI_Bcast(&crossoverRate, 1, MPI_DOUBLE, MASTER, MPI_COMM_WORLD);

    clock_gettime(CLOCK_MONOTONIC, &start);

    // Initialize population
    std::vector<Chromosome> population(populationSize);
    initializePopulation(population, numItems);

    // GA loop
    for (int i = 0; i < generations; i++) {
        evolvePopulation(population, weights, values, capacity, mutationRate, crossoverRate, reproductionRate);
        int done = i == generations - 1;
        MPI_Bcast(&done, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = end.tv_sec - start.tv_sec + (end.tv_nsec - start.tv_nsec) / 1e9;

    // Print results
    std::cout << "Best solution found:\n";
    std::cout << "Value = " << bestChromosome.fitness << "\n";
    std::cout << "Time elapsed: " << elapsed << " seconds\n";

    MPI_Finalize();
    return 0;
}
