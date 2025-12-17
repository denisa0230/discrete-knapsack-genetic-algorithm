#ifndef GENETIC_ALGORITHM_H
#define GENETIC_ALGORITHM_H

#include <vector>

// Chromosome representation
struct Chromosome {
    std::vector<int> genes;
    int fitness;
};

// Fitness calculation
int calculateFitness(const Chromosome& c,
                     const std::vector<int>& weights,
                     const std::vector<int>& values,
                     int capacity);

// Initialize population with random chromosomes
void initializePopulation(std::vector<Chromosome>& population, int numItems);

// Perform tournament selection
Chromosome tournamentSelection(const std::vector<Chromosome>& population);

// Create a child chromosome via single-point crossover
Chromosome crossover(const Chromosome& p1, const Chromosome& p2);

// Mutate a chromosome
void mutate(Chromosome& c, double mutationRate);

// Update global best chromosome
void updateBest(const std::vector<Chromosome>& population);

// Evolve population for one generation
void evolvePopulation(std::vector<Chromosome>& population,
                      const std::vector<int>& weights,
                      const std::vector<int>& values,
                      int capacity,
                      double mutationRate,
                      double crossoverRate,
                      double reproductionRate);

Chromosome fillPopulation(const std::vector<Chromosome>& population,
                          double crossoverRate,
                          double mutationRate);

#endif
