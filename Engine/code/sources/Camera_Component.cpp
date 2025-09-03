
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Camera_Component.hpp"

#include <Camera.hpp>

namespace Engine
{
	namespace Components
	{
		void Camera_Component::set_orthographic(bool enable) const
		{
			model->set_orthographic(enable);
		}

		void Camera_Component::set(float new_fov, float new_near, float new_far, float new_aspect_ratio) const
		{
			model->set(new_fov, new_near, new_far, new_aspect_ratio);
		}

		void Camera_Component::set_fov(float new_fov) const
		{
			model->set_fov(new_fov);
		}

		void Camera_Component::set_near(float new_near) const
		{
			model->set_near(new_near);
		}

		void Camera_Component::set_far(float new_far) const
		{
			model->set_far(new_far);
		}

		void Camera_Component::set_aspect_ratio(float new_aspect_ratio) const
		{
			model->set_aspect_ratio(new_aspect_ratio);
		}
	}

}
