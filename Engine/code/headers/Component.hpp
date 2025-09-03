
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <memory>


namespace Engine
{
	// Forward Declaration
	class Entity;

	namespace Components
	{
		struct Component
		{

			Entity* owner = nullptr;

		public:

			virtual ~Component() = default;

		};
	}

}
