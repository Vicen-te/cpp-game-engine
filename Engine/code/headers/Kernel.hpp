
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <algorithm>
#include <vector>
#include <queue>
#include <cstdlib>

#include "Task.hpp"
#include "Task_Wrapper.hpp"
#include "Timer.hpp"


namespace Engine
{
	// Otra manera sería exponiendo en una clase personalizada con el using el atributo 
	// o crear un método para devolver el contenedor
	template <typename T, typename Container = std::vector<T>, typename Compare = std::greater<T>>
	struct HackedQueue : private std::priority_queue<T, Container, Compare>
	{
		static Container& Container(std::priority_queue<T, Container, Compare>& queue)
		{
			return queue.* & HackedQueue::c; // Referencia de puntero a miembro (contendor)
		}
	};

	// 3 template parameters: 
	template <typename T, typename Container = std::vector<T>, typename Compare = std::greater<T>>
	Container& get_container(std::priority_queue<T, Container, Compare>& queue)
	{
		return HackedQueue<T, Container, Compare>::Container(queue);  // Return vector container 
	}

	using namespace Tasks;

	class Kernel
	{

		std::priority_queue<Task_Wrapper, std::vector<Task_Wrapper>, std::greater<Task_Wrapper>> tasks_pq;
		std::vector<Task_Wrapper>& tasks = get_container(tasks_pq);

		bool exit = false;
		Timer timer;

	public:

		void run();

		inline void add(Task& task)
		{
			Task_Wrapper task_wrapper(&task);
			tasks_pq.push(task_wrapper);
		}

		inline void execute(std::vector< Task_Wrapper >& tasks, float frame_duration)
		{
			for (auto& item : tasks)
				item.execute(frame_duration);
		}

		inline void finalize(std::vector< Task_Wrapper >& tasks)
		{
			for (auto& item : tasks)
				item.finalize();
		}

		inline void stop()
		{
			exit = true;
		}
	};

}