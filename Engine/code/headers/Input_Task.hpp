
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// Custom
#include "Task.hpp"
#include "Event.hpp"
#include "Message.hpp"


namespace Engine
{

	using namespace Events;
	using namespace Messages;

	// Forward Declaration
	class Scene;

	namespace Tasks
	{
		class Input_Task : public Task
		{

			Scene* scene;

		private:

			void send_message(EventType type, int value);
			Message create_message(EventType type);
			void send_message(Message message);

		public:

			Input_Task(Scene* given_scene, unsigned given_priority) : scene(given_scene), Task(given_priority) {}
			void execute(float deltaTime) override;

		};

	}

}
