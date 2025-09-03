
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Task.hpp"

namespace Engine::Tasks
{
	struct Task_Wrapper
	{

		Task* task;

		Task_Wrapper(Task* task) : task(task) { }

		inline void execute(float deltaTime)
		{
			task->execute(deltaTime);
		}

		inline void finalize()
		{
			task->finalize();
		}

		inline bool operator < (const Task_Wrapper& other) const
		{
			return *this->task < *other.task;
		}

		inline bool operator > (const Task_Wrapper& other) const
		{
			return *this->task > *other.task;
		}

	};

}
