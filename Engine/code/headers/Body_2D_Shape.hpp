
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "maths.hpp"
using namespace Engine::Math;

namespace Engine
{
	namespace Components
	{
		class Rigid_Body_2D_Component;

		// Subcomponent (owns to a component, but is not a component).
		struct Body_2D_Shape
		{

			enum Type
			{
				none = -1,
				circle = 0,
				box = 4,
				edge = 1,
				polygon = 2,
				chain = 3
			};

			// float radius; // For polygonal shapes this must be polygonRadius

			Type type;
			float friction;
			float restitution;
			float restitutionThreshold;
			float density;
			bool trigger;
			uint16_t flag;
			uint16_t colide_flag;

			Body_2D_Shape()
				:
				type(none),
				friction(0.2f),
				restitution(0.0f),
				restitutionThreshold(1.0f),
				density(0.0f),
				trigger(false)
				//flag(max<uint16_t>()),
				//colide_flag(max<uint16_t>())
			{

			}

			virtual ~Body_2D_Shape() = default;
			inline Type GetType() const { return type; }


			//virtual Body_Shape* Clone() const;

			//virtual int32_t GetChildCount() const;

			//virtual bool HasPoint(const Vector2f& p) const;

			//virtual bool RayCast(b2RayCastOutput* output, const b2RayCastInput& input,
			//	const b2Transform& transform, int32_t childIndex) const = 0;

			//virtual void ComputeAABB(b2AABB* aabb,  int32 childIndex) const = 0;

			//virtual void ComputeMass(b2MassData* massData, float density) const = 0;


		};
	}
	
}
