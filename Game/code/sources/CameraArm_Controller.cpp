
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/CameraArm_Controller.hpp"

#include <maths.hpp>
#include <string>
#include <Event.hpp>
#include <Entity.hpp>
#include <Transform_Component.hpp>


using namespace Engine::Events;
using namespace Engine::Math;

namespace Game
{
	void CameraArm_Controller::update(float deltaTime)
	{
		Vector3f origin = Vector3f(0);

		// Calcular la nueva posición de la cámara en coordenadas esféricas
		float x_position = distanceFromObject * glm::cos(azimuth) * glm::cos(inclination);
		float z_position = distanceFromObject * glm::sin(azimuth) * glm::cos(inclination);
		float y_position = distanceFromObject * glm::sin(inclination);

		// Actualizar la posición de la cámara en relación con el objeto de enfoque
		Vector3f cameraPosition = origin + Vector3f(x_position, y_position, z_position); // * deltaTime;
		owner->get_component<Transform_Component>()->position = cameraPosition;

		// Calcular el vector de dirección hacia el objeto desde la cámara
		Vector3f direction = glm::normalize(cameraPosition - origin);

		// Calcular los ángulos de Euler a partir del vector de dirección
		yaw = glm::atan(direction.x, direction.z);
		float projectionLength = std::sqrt(direction.x * direction.x + direction.z * direction.z);
		pitch = atan2(direction.y, projectionLength);

		// Crear un vector con los ángulos de Euler
		Vector3f cameraRotation = Vector3f(-pitch, yaw, 0.0f);

		// Asignar la rotación
		owner->get_component<Transform_Component>()->rotation = cameraRotation;
	}

	void CameraArm_Controller::handle(const Message& message)
	{
		if (message.id == std::to_string(EventType::MOUSEBUTTONDOWN))
		{
			switch (message.get<int>(std::to_string(EventType::MOUSEBUTTONDOWN)))
			{
				case MouseButton::BUTTON_RIGHT:
				{
					if (not can_move)
					{
						azimuth_difference = azimuth_end - (mouse_sensibility * mouse_deltaX);
						inclination_difference = inclination_end - (mouse_sensibility * mouse_deltaY);
					}
					can_move = true;
					break;
				}
			}
		}
		if (message.id == std::to_string(EventType::MOUSEBUTTONUP))
		{
			switch (message.get<int>(std::to_string(EventType::MOUSEBUTTONUP)))
			{
				case MouseButton::BUTTON_RIGHT:
				{
					can_move = false;
					azimuth_end = azimuth;
					inclination_end = inclination;
					break;
				}
			}
		}
		else if (message.id == std::to_string(EventType::MOUSEMOTION))
		{
			// Supongamos que mouseDeltaX y mouseDeltaY son las cantidades de cambio en las posiciones X e Y del ratón
			mouse_deltaX = (float)message.get<float>("X");
			mouse_deltaY = (float)message.get<float>("Y");

			if (not can_move) return;

			// Incrementar o disminuir los ángulos de azimuth e inclination según el movimiento del ratón
			azimuth = mouse_sensibility * mouse_deltaX + azimuth_difference;
			inclination = mouse_sensibility * mouse_deltaY + inclination_difference; // Puedes invertir esto dependiendo de la dirección del movimiento
		}
	}
}
