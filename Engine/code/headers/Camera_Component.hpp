
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Component.hpp"

namespace glt
{
	class Camera;
}

namespace Engine
{

    namespace Components
    {
        struct Camera_Component : public Component
        {
            ~Camera_Component() = default;
            std::shared_ptr< glt::Camera > model = nullptr;


            void set_orthographic(bool enable) const;
            void set(float new_fov, float new_near, float new_far, float new_aspect_ratio) const;
            void set_fov(float new_fov) const;
            void set_near(float new_near) const;
            void set_far(float new_far) const;
            void set_aspect_ratio(float new_aspect_ratio) const;
        };
    }

}
