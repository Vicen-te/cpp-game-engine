
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Component.hpp"
#include "Controller.hpp"

namespace Engine
{
	using namespace Scripts;

	namespace Components
	{
		// Mixcomponent
		struct Control_Component : public Component, public Controller { };

	}

}
