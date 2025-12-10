#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <pthread.h>
#include <semaphore.h>
#include "genetic_algorithm.h"
#include "thread_data.h"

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

void* thread_start(void* p_thread_data)
{
    tl_thread_data = *static_cast<thread_data*>(p_thread_data);

    while (true)
    {
        sem_wait(&sem);
        if (done_threads)
            return NULL;
        int index = ctr.fetch_add(1);
        while (index < (int)tasks.size())
        {
            tasks[index]();
            index = ctr.fetch_add(1);
        }
        pthread_barrier_wait(&barrier);
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Not enough arguments";
        return 1;
    }
    NUM_THREADS = std::stoi(argv[1]);
    srand(time(NULL));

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

    std::vector<pthread_t> threads(NUM_THREADS);
    std::vector<thread_data> th_data(NUM_THREADS);
    sem_init(&sem, 0, 0);
    pthread_barrier_init(&barrier, NULL, NUM_THREADS + 1);
    done_threads = false;
    for (std::size_t i = 0; i < NUM_THREADS; i++)
    {
        th_data[i].id = i;
        th_data[i].seed = rand();
        pthread_create(&threads[i], NULL, thread_start, &th_data[i]);
    }

    // GA loop
    for (int i = 0; i < generations; i++) {
        evolvePopulation(population, weights, values, capacity, mutationRate, crossoverRate, reproductionRate);
    }

    done_threads = true;
    for (std::size_t i = 0; i < NUM_THREADS; i++)
        sem_post(&sem);

    for (std::size_t i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = end.tv_sec - start.tv_sec + (end.tv_nsec - start.tv_nsec) / 1e9;

    // Print results
    std::cout << "Best solution found:\n";
    std::cout << "Value = " << bestChromosome.fitness << "\n";
    std::cout << "Time elapsed: " << elapsed << " seconds\n";

    return 0;
}
