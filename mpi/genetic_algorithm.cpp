#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include "genetic_algorithm.h"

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
        if ((double)rand() / RAND_MAX < crossoverRate) {
            child = crossover(p1, p2);
        } else {
            child = p1;  // no crossover, copy parent
        }

        mutate(child, mutationRate);

        newPopulation.push_back(child);
    }

    population = newPopulation;
}
