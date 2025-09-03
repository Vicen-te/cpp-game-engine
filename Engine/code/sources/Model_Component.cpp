
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.


#include "../headers/Model_Component.hpp"

// OpenGLToolkit
#include <Node.hpp>
#include <Model.hpp>
#include <Model_Obj.hpp>
#include <Render_Node.hpp>

// Custom
#include "../headers/Entity.hpp"


namespace Engine
{

	namespace Components
	{
		void Model_Component::set_material_color(Engine::Math::Vector3f new_material_color) const
		{
			if (model)
			{
				glt::Vector3 glt_material(new_material_color.r, new_material_color.g, new_material_color.b);
				model->set_material_color(glt_material);
			}
		}
	}

}