
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Body_2D.hpp"
#include "../headers/Entity.hpp"
#include <Box2D/Box2D.h>

namespace Engine
{
	namespace Components
	{
		Body_2D::Body_2D(Other_Body* other_body)
		{
			body = other_body;
		}

		Other_Body* Body_2D::get() const
		{
			return body;
		}

		std::string Body_2D::get_owner_id()
		{
			return reinterpret_cast<Entity*>(body->GetUserData().pointer)->get_id();
		}
	}

}