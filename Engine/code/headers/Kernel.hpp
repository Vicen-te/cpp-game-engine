
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <algorithm>
#include <vector>
#include <cstdlib>

#include "Task.hpp"
#include "Task_Wrapper.hpp"
#include "Timer.hpp"


namespace Engine
{
	using namespace Tasks;

	class Kernel
	{

		std::vector<Task_Wrapper> tasks; //< always sorted, lowest priority value first

		bool exit = false;
		Timer timer;

	public:

		void run();

		inline void add(Task& task)
		{
			Task_Wrapper task_wrapper(&task);
			tasks.insert(std::upper_bound(tasks.begin(), tasks.end(), task_wrapper), task_wrapper);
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