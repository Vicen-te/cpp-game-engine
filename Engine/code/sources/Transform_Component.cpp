
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Transform_Component.hpp"

namespace Engine
{

	namespace Components
	{
		Transform_Component::Transform_Component(Transform_Component* parent)
			:
			parent(parent),
			position(Vector3f(0)),
			scale(Vector3f(1)),
			rotation(Vector3f(0))
		{}

		Transform_Component::Transform_Component()
			:
			parent(nullptr),
			position(Vector3f(0)),
			scale(Vector3f(1)),
			rotation(Vector3f(0))
		{}

		Matrix44 Transform_Component::get_transform_matrix()
		{
			glm::mat4 matrix(1);

			matrix = glm::translate(matrix, position);
			matrix = glm::rotate(matrix, rotation.z, glm::vec3(0, 0, 1));
			matrix = glm::rotate(matrix, rotation.y, glm::vec3(0, 1, 0));
			matrix = glm::rotate(matrix, rotation.x, glm::vec3(1, 0, 0));
			matrix = glm::scale(matrix, scale);

			// conbinación de la matriz de transformación de la entidad padre con la hija.
			return parent ? parent->get_transform_matrix() * matrix : matrix;
		}

		void Transform_Component::set_rotation_degrees(Vector3f given_rotation)
		{
			// degrees * (std::numbers::pi / 180);
			this->rotation.x = glm::radians(given_rotation.x);
			this->rotation.y = glm::radians(given_rotation.y);
			this->rotation.z = glm::radians(given_rotation.z); 
		}

		Vector3f Transform_Component::get_rotation_degrees() const
		{
			return glm::degrees(rotation); //< radians * (180 / std::numbers::pi);
		}
	}
	
}
