#ifndef THREAD_DATA_H
#define THREAD_DATA_H

#include <functional>
#include <utility>
#include <vector>
#include <cmath>
#include <atomic>
#include <pthread.h>
#include "custom_semaphore.h"

extern int NUM_THREADS;
extern std::atomic<int> ctr;
extern Semaphore sem;
extern pthread_barrier_t barrier;
extern std::atomic_bool done_threads;

struct thread_data
{
    int id;
    int seed;
};

class Task {
public:
    Task() = default;

    // Accept any callable and its arguments.
    template <typename Func, typename... Args>
    Task(Func&& f, Args&&... args) {
        bind(std::forward<Func>(f), std::forward<Args>(args)...);
    }

    // Rebind if needed
    template <typename Func, typename... Args>
    void bind(Func&& f, Args&&... args) {
        // Bind the function and arguments into a void() job
        job = [fn = std::forward<Func>(f),
               tup = std::make_tuple(std::forward<Args>(args)...)]() mutable {
            std::apply(fn, tup);
        };
    }

    // Called by thread
    void operator()() const;

    bool valid() const;

private:
    std::function<void()> job;
};

template <typename Func, typename Vector, typename... Params>
std::vector<Task> create_tasks_from_vector_index(
    Vector& vec,
    int NUM_THREADS,
    Func&& func,
    Params&&... params)
{
    std::vector<Task> tasks;
    tasks.reserve(NUM_THREADS);

    size_t total = vec.size();
    size_t baseChunk = total / NUM_THREADS;
    size_t remainder = total % NUM_THREADS;

    size_t start = 0;

    for (int i = 0; i < NUM_THREADS; ++i) {
        size_t chunk = baseChunk + (i < remainder ? 1 : 0);
        size_t end   = start + chunk;

        // Pass vector by reference and indices
        tasks.emplace_back(
            func,
            std::ref(vec),
            start,
            end,
            std::forward<Params>(params)...
        );

        start = end;
    }

    return tasks;
}


extern thread_local thread_data tl_thread_data;
extern std::vector<Task> tasks;

#endif