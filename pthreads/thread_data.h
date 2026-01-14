#ifndef THREAD_DATA_H
#define THREAD_DATA_H

#include <any>
#include <atomic>
#include <functional>
#include <memory>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>
#include <cstddef>
#include <pthread.h>
#include <semaphore.h>

extern std::size_t NUM_THREADS;
extern std::atomic<int> ctr;
extern sem_t sem;
extern pthread_barrier_t barrier;
extern std::atomic_bool done_threads;

struct thread_data
{
    int id;
    unsigned int seed;
};

class Task
{
public:
	Task() = default;

	template <typename Func, typename... Args>
	Task(Func&& f, Args&&... args)
	{
		using RetType = std::invoke_result_t<std::decay_t<Func>, std::decay_t<Args>...>;
		if constexpr (std::is_void_v<RetType>)
		{
			job = [
				fn = std::forward<Func>(f),
				tup = std::make_tuple(std::forward<Args>(args)...)
			]() mutable {
				std::apply(fn, tup);
			};
		}
		else
		{
			auto p = std::make_shared<RetType>();
			ret = p;
			job = [
				fn = std::forward<Func>(f),
				tup = std::make_tuple(std::forward<Args>(args)...),
				p
			]() mutable {
				*p = std::apply(fn, tup);
			};
		}
	}
	
	void operator()() const;
	
	template <typename T>
	T get() const
	{
		auto p = std::any_cast<std::shared_ptr<T>>(ret);
		if (!p)
			throw std::runtime_error("No value returned by task yet");
		return *p;
	}
	
private:
	std::function<void()> job;
	std::any ret;
};

template <typename Func, typename Vector, typename... Params>
std::vector<Task> create_tasks_from_vector(
	Vector& vec,
	Func&& func,
	Params&&... params)
{
	std::vector<Task> tasks;
	tasks.reserve(NUM_THREADS);
	std::size_t total = vec.size();
	std::size_t tasks_per_thread = total / NUM_THREADS;
	std::size_t remainder = total % NUM_THREADS;

	std::size_t start = 0;
	for (std::size_t i = 0; i < NUM_THREADS; i++)
	{
		std::size_t num_tasks = tasks_per_thread;
		if (i < remainder)
			num_tasks++;
		std::size_t end = start + num_tasks;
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