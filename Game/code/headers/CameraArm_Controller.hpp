
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>
#include <Entity.hpp>

using namespace Engine::Scripts;
using namespace Engine::Components;
using namespace Engine::Messages;


namespace Game
{

	class CameraArm_Controller : public Control_Component, public Message_Listener
	{
		float distanceFromObject = 1.0f; // Distancia de la cámara al objeto
		float yaw = 0, pitch = 0;

		// Obtener la posición del objeto de enfoque
		float inclination = 0.f, azimuth = 0.f;

		float mouse_deltaX, mouse_deltaY;
		float azimuth_difference = 0.f, azimuth_end = 0.f;
		float inclination_difference = 0.f, inclination_end = 0.f;
		float mouse_sensibility = 0.01f;
		bool can_move = false;

	public:
		void update(float deltaTime) override;
		void handle(const Message& message) override;

		inline void set_arm_length(const float length)
		{
			distanceFromObject = length;

			azimuth_end = azimuth = owner->get_component<Transform_Component>()->rotation.y;
			inclination_end = inclination = owner->get_component<Transform_Component>()->rotation.x;
		}

		inline const float get_yaw() const
		{
			return yaw;
		}

		inline const float get_pitch() const
		{
			return pitch;
		}
	};

}
