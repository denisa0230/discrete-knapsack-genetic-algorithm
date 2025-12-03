#ifndef CUSTOM_SEMAPHORE_H
#define CUSTOM_SEMAPHORE_H

#include <mutex>
#include <condition_variable>

class Semaphore {
public:
    explicit Semaphore(int count = 0) : count_(count) {}

    void acquire();

    bool try_acquire();

    void release();

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    int count_;
};

#endif