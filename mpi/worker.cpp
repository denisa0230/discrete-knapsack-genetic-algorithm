#include <vector>
#include <cstdlib>
#include <mpi.h>
#include "worker.h"
#include "genetic_algorithm.h"

void workerLoop()
{
    int numItems;
    MPI_Bcast(&numItems, 1, MPI_INT, MASTER, MPI_COMM_WORLD);

    std::vector<int> weights(numItems);
    MPI_Bcast(weights.data(), numItems, MPI_INT, MASTER, MPI_COMM_WORLD);

    std::vector<int> values(numItems);
    MPI_Bcast(values.data(), numItems, MPI_INT, MASTER, MPI_COMM_WORLD);

    int populationSize;
    MPI_Bcast(&populationSize, 1, MPI_INT, MASTER, MPI_COMM_WORLD);

    int capacity;
    MPI_Bcast(&capacity, 1, MPI_INT, MASTER, MPI_COMM_WORLD);

    double mutationRate;
    MPI_Bcast(&mutationRate, 1, MPI_DOUBLE, MASTER, MPI_COMM_WORLD);

    double crossoverRate;
    MPI_Bcast(&crossoverRate, 1, MPI_DOUBLE, MASTER, MPI_COMM_WORLD);

    std::vector<Chromosome> population(populationSize);
    for (auto& c : population)
        c.genes.resize(numItems);

    int done = 0;
    while (!done)
    {
        int tasks_per_process = populationSize / numTasks;
        for (int i = 0; i < tasks_per_process; i++)
        {
            MPI_Recv(population[i].genes.data(),
                     numItems,
                     MPI_INT,
                     MASTER,
                     CALC_FITNESS_SEND_TAG,
                     MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
        }
        for (int i = 0; i < tasks_per_process; i++)
            population[i].fitness = calculateFitness(population[i], weights, values, capacity);
        for (int i = 0; i < tasks_per_process; i++)
        {
            MPI_Send(&population[i].fitness,
                     1,
                     MPI_INT,
                     MASTER,
                     CALC_FITNESS_RECV_TAG,
                     MPI_COMM_WORLD);
        }

        int reproduceCount;
        MPI_Bcast(&reproduceCount, 1, MPI_INT, MASTER, MPI_COMM_WORLD);

        for (int i = 0; i < populationSize; i++)
        {
            MPI_Bcast(population[i].genes.data(), numItems, MPI_INT, MASTER, MPI_COMM_WORLD);
            MPI_Bcast(&population[i].fitness, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
        }

        int numNewChromosomes = populationSize - reproduceCount;
        tasks_per_process = numNewChromosomes / numTasks;
        std::vector<Chromosome> newPop;
        for (int i = 0; i < tasks_per_process; i++)
            newPop.push_back(fillPopulation(population, crossoverRate, mutationRate));

        for (int i = 0; i < tasks_per_process; i++)
            MPI_Send(newPop[i].genes.data(),
                     numItems,
                     MPI_INT,
                     MASTER,
                     TOURNAMENT_SELECTION_TAG,
                     MPI_COMM_WORLD);

        MPI_Bcast(&done, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    std::exit(0);
}