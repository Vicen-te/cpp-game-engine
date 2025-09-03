
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <string>
#include "maths.hpp"
#include "Component.hpp"

// Forward Declaration
namespace glt
{
	class Model;
}

namespace Engine
{

	namespace Components
	{
		struct Model_Component : public Component
		{

			std::string path;
			std::shared_ptr< glt::Model > model;
			bool visible;

			Model_Component(std::string given_path) : path(given_path), model(nullptr), visible(true) {}
			~Model_Component() = default;

			void set_material_color(Engine::Math::Vector3f new_material_color) const;
			inline void set_visible(bool enable) { visible = enable; }
			inline const bool get_visible() const { return visible; }

		};
	}

}
