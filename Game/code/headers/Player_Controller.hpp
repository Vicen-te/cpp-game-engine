
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>

#include "CameraArm_Controller.hpp"

using namespace Engine::Components;
using namespace Engine::Messages;

namespace Game
{

	class Player_Controller : public Control_Component, public Message_Listener
	{
		int x = 0, z = 0;

		float increment_velocity = 3;
		float default_velocity = 1;
		float velocity = default_velocity;

		CameraArm_Controller* camera_arm_component;

	private:

		float get_yaw();

	public:

		void update(float deltaTime) override;
		void handle(const Message& message) override;
		void set_camera_arm(CameraArm_Controller* given_camera_arm_component);

	};

}
