// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../code/headers/Kernel.hpp"

#include <iostream>
#include <memory>
#include <vector>

namespace
{
	int failures = 0;

	void check(bool condition, const char* what)
	{
		std::cout << (condition ? "ok   " : "FAIL ") << what << '\n';
		if (!condition) ++failures;
	}

	// Writes its id every frame and stops the kernel after the given number of frames.
	struct Recorder : Engine::Tasks::Task
	{
		std::vector<int>& log;
		Engine::Kernel& kernel;
		int id;
		int frames_left;
		int finalized = 0;

		Recorder(unsigned priority, int id, std::vector<int>& log, Engine::Kernel& kernel, int frames)
			: Task(priority), log(log), kernel(kernel), id(id), frames_left(frames) {}

		void execute(float) override
		{
			log.push_back(id);
			if (--frames_left == 0) kernel.stop();
		}

		void finalize() override { ++finalized; }
	};

	void tasks_run_by_priority_whatever_the_insertion_order()
	{
		Engine::Kernel kernel;
		std::vector<int> log;
		std::vector<std::unique_ptr<Recorder>> tasks;
		for (int priority : { 5, 3, 8, 1, 4, 2, 7, 6 })
		{
			tasks.push_back(std::make_unique<Recorder>(priority, priority, log, kernel, 2));
			kernel.add(*tasks.back());
		}

		kernel.run();

		const std::vector<int> two_frames{ 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8 };
		check(log == two_frames, "tasks run by priority, two whole frames");

		bool finalized_once = true;
		for (auto& task : tasks) finalized_once = finalized_once && task->finalized == 1;
		check(finalized_once, "every task is finalized once");
	}

	void equal_priorities_keep_the_insertion_order()
	{
		Engine::Kernel kernel;
		std::vector<int> log;
		std::vector<std::unique_ptr<Recorder>> tasks;
		for (int id = 0; id < 6; ++id)
		{
			tasks.push_back(std::make_unique<Recorder>(1, id, log, kernel, 1));
			kernel.add(*tasks.back());
		}

		kernel.run();
		check(log == std::vector<int>{ 0, 1, 2, 3, 4, 5 }, "equal priorities keep the insertion order");
	}
}

int main()
{
	tasks_run_by_priority_whatever_the_insertion_order();
	equal_priorities_keep_the_insertion_order();
	return failures == 0 ? 0 : 1;
}
