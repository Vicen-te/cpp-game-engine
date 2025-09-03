
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Component.hpp"

namespace glt
{
	class Light;
}


namespace Engine
{
	namespace Components
	{
		struct Light_Component : public Component
		{
			std::shared_ptr< glt::Light > model = nullptr;
			~Light_Component() = default;
		};
	}
	
}
