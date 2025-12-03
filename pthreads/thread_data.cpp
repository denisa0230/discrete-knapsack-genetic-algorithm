#include <vector>
#include <atomic>
#include <pthread.h>
#include "custom_semaphore.h"
#include "thread_data.h"

int NUM_THREADS;
thread_local thread_data tl_thread_data;
std::vector<Task> tasks;
std::atomic<int> ctr;
std::atomic_bool done_threads;
Semaphore sem(0);
pthread_barrier_t barrier;

void Task::operator()() const
{
    if (job) job();
}

bool Task::valid() const
{
    return (bool)job;
}