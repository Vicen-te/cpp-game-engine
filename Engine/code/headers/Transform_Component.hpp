
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "maths.hpp"
#include "Component.hpp"

namespace Engine
{

	using namespace Math;

	namespace Components
	{

		struct Transform_Component : public Component
		{

			Transform_Component* parent;

			Vector3f position;
			Vector3f scale; // default = 0, nothing will appear on the scene.
			Vector3f rotation; // radians

		public:

			Transform_Component(Transform_Component* parent);
			Transform_Component();

			~Transform_Component() = default;

			inline Vector3f get_position()
			{
				return parent ? parent->get_position() + position : position;
			}

			inline Vector3f get_rotation()
			{
				return parent ? parent->get_rotation() + rotation : rotation;
			}

			inline Vector3f get_scale()
			{
				return parent ? parent->get_scale() + scale : scale;
			}

			inline Transform_Component* get_parent()
			{
				return parent ? get_parent() : this;
			}

			// Multiples transformaciones conbinadas en una matriz (renderer mutiplicar los vertices por esta matriz).
			Matrix44 get_transform_matrix();

			void set_rotation_degrees(Vector3f given_rotation);
			Vector3f get_rotation_degrees() const;
		};

	}

}
