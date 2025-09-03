
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once


namespace Engine
{

	namespace Tasks
	{

		class Task
		{

			/// Cuando menor es el valor mayor es la prioridad.
			/// Un valor entre 1 y 10. 
			unsigned priority;

		public:

			Task(unsigned given_priority) : priority(given_priority) {}

			unsigned const get_priority() const { return priority; }

			virtual void initialize() {}
			virtual void finalize() {}

			virtual void execute(float deltaTime) = 0;

			inline bool operator < (const Task& other) const
			{
				return this->priority < other.priority;
			}

			inline bool operator > (const Task& other) const
			{
				return this->priority > other.priority;
			}

		};

	}

}
