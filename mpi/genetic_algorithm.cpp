#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <mpi.h>
#include "genetic_algorithm.h"
#include "worker.h"

// Global best chromosome
Chromosome bestChromosome;

// Calculate fitness of a chromosome
int calculateFitness(const Chromosome& c,
                     const std::vector<int>& weights,
                     const std::vector<int>& values,
                     int capacity)
{
    int totalWeight = 0, totalValue = 0;

    for (int i = 0; i < (int)c.genes.size(); i++) {
        if (c.genes[i] == 1) {
            totalWeight += weights[i];
            totalValue  += values[i];
        }
    }

    if (totalWeight > capacity) 
        return 0;   // penalize overweight

    return totalValue;
}

void initializePopulation(std::vector<Chromosome>& population, int numItems)
{
    for (auto& c : population) {
        c.genes.resize(numItems);
        for (int i = 0; i < numItems; i++) {
            c.genes[i] = (rand() % 100 < 1) ? 1 : 0; // 1% chance of being 1
        }
    }
}

Chromosome tournamentSelection(const std::vector<Chromosome>& population)
{
    int i = rand() % population.size();
    int j = rand() % population.size();
    return (population[i].fitness > population[j].fitness) 
            ? population[i] 
            : population[j];
}

Chromosome crossover(const Chromosome& c1, const Chromosome& c2)
{
    int n = c1.genes.size();
    int point = rand() % n;

    Chromosome child;
    child.genes.resize(n);

    for (int i = 0; i < n; i++) {
        child.genes[i] = (i < point) ? c1.genes[i] : c2.genes[i];
    }

    return child;
}

void mutate(Chromosome& c, double mutationRate)
{
    for (int i = 0; i < (int)c.genes.size(); i++) {
        if ((double)rand() / RAND_MAX < mutationRate) {
            c.genes[i] = 1 - c.genes[i];
        }
    }
}

void updateBest(const std::vector<Chromosome>& population)
{
    for (const auto& c : population) {
        if (c.fitness > bestChromosome.fitness) {
            bestChromosome = c;
        }
    }
}

Chromosome fillPopulation(const std::vector<Chromosome>& population,
                          double crossoverRate,
                          double mutationRate)
{
    Chromosome p1 = tournamentSelection(population);
    Chromosome p2 = tournamentSelection(population);

    Chromosome child;

    // Apply crossover depending on rate
    if ((double)rand() / RAND_MAX < crossoverRate) {
        child = crossover(p1, p2);
    } else {
        child = p1;  // no crossover, copy parent
    }

    mutate(child, mutationRate);
    return child;
}

void evolvePopulation(std::vector<Chromosome>& population,
                      const std::vector<int>& weights,
                      const std::vector<int>& values,
                      int capacity,
                      double mutationRate,
                      double crossoverRate,
                      double reproductionRate)
{
    size_t populationSize = population.size();

    // 1. Evaluate fitness
    // for (auto& c : population)
    //     c.fitness = calculateFitness(c, weights, values, capacity);
    {
        size_t tasks_per_process = populationSize / numTasks;
        size_t remainder = populationSize % numTasks;
        for (int worker = 1; worker <= numTasks; worker++)
            for (size_t i = 0; i < tasks_per_process; i++)
            {
                int idx = (worker - 1) * tasks_per_process + i;
                MPI_Send(population[idx].genes.data(),
                         population[idx].genes.size(),
                         MPI_INT,
                         worker,
                         CALC_FITNESS_SEND_TAG,
                         MPI_COMM_WORLD);
            }
        for (size_t i = 0; i < remainder; i++)
        {
            int idx = numTasks * tasks_per_process + i;
            population[idx].fitness = calculateFitness(population[idx], weights, values, capacity);
        }

        for (int worker = 1; worker <= numTasks; worker++)
            for (size_t i = 0; i < tasks_per_process; i++)
            {
                int idx = (worker - 1) * tasks_per_process + i;
                MPI_Recv(&population[idx].fitness,
                         1,
                         MPI_INT,
                         worker,
                         CALC_FITNESS_RECV_TAG,
                         MPI_COMM_WORLD,
                         MPI_STATUS_IGNORE);
            }
    }

    // Sort for reproduction (elitism)
    std::sort(population.begin(), population.end(),
              [](const Chromosome& a, const Chromosome& b) {
                  return a.fitness > b.fitness;
              });

    updateBest(population);

    // Number of elite survivors
    int reproduceCount = reproductionRate * populationSize;

    static std::vector<Chromosome> newPopulation;
    newPopulation.resize(0);
    newPopulation.reserve(populationSize);

    // 2. Reproduction (copy best individuals)
    for (int i = 0; i < reproduceCount; i++) {
        newPopulation.push_back(population[i]);  // copy directly
    }

    // 3. Fill rest of new population
    {
        MPI_Bcast(&reproduceCount, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
        for (size_t i = 0; i < populationSize; i++)
        {
            MPI_Bcast(population[i].genes.data(),
                      population[i].genes.size(),
                      MPI_INT,
                      MASTER,
                      MPI_COMM_WORLD);
            MPI_Bcast(&population[i].fitness, 1, MPI_INT, MASTER, MPI_COMM_WORLD);
        }
        int numNewChromosomes = populationSize - newPopulation.size();
        size_t tasks_per_process = numNewChromosomes / numTasks;
        size_t remainder = numNewChromosomes % numTasks;
        for (size_t i = 0; i < remainder; i++)
            newPopulation.push_back(fillPopulation(population, crossoverRate, mutationRate));
        for (int worker = 1; worker <= numTasks; worker++)
            for (size_t i = 0; i < tasks_per_process; i++)
            {
                Chromosome c;
                c.genes = std::vector<int>(population[0].genes.size());
                MPI_Recv(c.genes.data(),
                         c.genes.size(),
                         MPI_INT,
                         worker,
                         TOURNAMENT_SELECTION_TAG,
                         MPI_COMM_WORLD,
                         MPI_STATUS_IGNORE);
                newPopulation.push_back(c);
            }
    }

    std::swap(population, newPopulation);
}
