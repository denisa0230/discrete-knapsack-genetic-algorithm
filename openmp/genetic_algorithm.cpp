#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <omp.h>
#include "genetic_algorithm.h"

unsigned int seed;
#pragma omp threadprivate(seed)

int localBestFitness;
#pragma omp threadprivate(localBestFitness)

// Global best chromosome
Chromosome bestChromosome;

// Calculate fitness of a chromosome
int calculateFitness(const Chromosome& c,
                     const std::vector<int>& weights,
                     const std::vector<int>& values,
                     int capacity)
{
    int totalWeight = 0, totalValue = 0;

    for (size_t i = 0; i < (int)c.genes.size(); i++) {
        if (c.genes[i] == 1) {
            totalWeight += weights[i];
            totalValue  += values[i];
        }
    }

    if (totalWeight > capacity) 
        return 0;   // penalize overweight

    return totalValue;
}

void init(std::vector<Chromosome>& population, int numItems)
{
    #pragma omp parallel
    {
        // Initialize thread-local seed
        seed = 42 + omp_get_thread_num();

        // Initialize chromosomes
        #pragma omp for
        for (int i = 0; i < (int)population.size(); i++) {
            Chromosome& c = population[i];
            c.genes.resize(numItems);
            for (int i = 0; i < numItems; i++) {
                c.genes[i] = (rand_r(&seed) % 100 < 1) ? 1 : 0; // 1% chance of being 1
            }
        }
    }
}

Chromosome tournamentSelection(const std::vector<Chromosome>& population)
{
    int i = rand_r(&seed) % population.size();
    int j = rand_r(&seed) % population.size();
    return (population[i].fitness > population[j].fitness) 
            ? population[i] 
            : population[j];
}

Chromosome crossover(const Chromosome& c1, const Chromosome& c2)
{
    int n = c1.genes.size();
    int point = rand_r(&seed) % n;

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
        if ((double)rand_r(&seed) / RAND_MAX < mutationRate) {
            c.genes[i] = 1 - c.genes[i];
        }
    }
}

void updateBest(const std::vector<Chromosome>& population)
{
    for (const auto& c : population) {
        if (c.fitness > localBestFitness) {
            localBestFitness = c.fitness;
        }
    }
}

int evolvePopulation(std::vector<Chromosome>& population,
                      const std::vector<int>& weights,
                      const std::vector<int>& values,
                      int capacity,
                      double mutationRate,
                      double crossoverRate,
                      double reproductionRate)
{
    size_t populationSize = population.size();

    // 1. Evaluate fitness
    for (auto& c : population)
        c.fitness = calculateFitness(c, weights, values, capacity);

    // Sort for reproduction (elitism)
    std::sort(population.begin(), population.end(),
              [](const Chromosome& a, const Chromosome& b) {
                  return a.fitness > b.fitness;
              });

    updateBest(population);

    // Number of elite survivors
    int reproduceCount = reproductionRate * populationSize;

    std::vector<Chromosome> newPopulation;
    newPopulation.reserve(populationSize);

    // 2. Reproduction (copy best individuals)
    for (int i = 0; i < reproduceCount; i++) {
        newPopulation.push_back(population[i]);  // copy directly
    }

    // 3. Fill rest of new population
    while (newPopulation.size() < populationSize) {
        Chromosome p1 = tournamentSelection(population);
        Chromosome p2 = tournamentSelection(population);

        Chromosome child;

        // Apply crossover depending on rate
        if ((double)rand_r(&seed) / RAND_MAX < crossoverRate) {
            child = crossover(p1, p2);
        } else {
            child = p1;  // no crossover, copy parent
        }

        mutate(child, mutationRate);

        newPopulation.push_back(child);
    }

    population = newPopulation;
    return localBestFitness;
}
