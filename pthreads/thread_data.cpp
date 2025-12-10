#include <vector>
#include <atomic>
#include <pthread.h>
#include <semaphore.h>
#include <cstddef>
#include "thread_data.h"

std::size_t NUM_THREADS;
thread_local thread_data tl_thread_data;
std::vector<Task> tasks;
std::atomic<int> ctr;
std::atomic_bool done_threads;
sem_t sem;
pthread_barrier_t barrier;

void Task::operator()() const
{
    if (job) job();
}

// bool Task::valid() const
// {
//     return (bool)job;
// }