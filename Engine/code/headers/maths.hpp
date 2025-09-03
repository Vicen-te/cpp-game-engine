
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "../../libraries/opengl-toolkit/headers/glm/glm.hpp"
#include "../../libraries/opengl-toolkit/headers/glm/gtc/type_ptr.hpp"
#include "../../libraries/opengl-toolkit/headers/glm/gtx/matrix_decompose.hpp"
#include "../../libraries/opengl-toolkit/headers/glm/gtc/matrix_transform.hpp"

#include <cmath>
#include <numbers>
#include <limits>


namespace Engine
{
    namespace Math
    {
        using Vector2f = glm::vec2;
        using Vector3f = glm::vec3;
        using Vector4f = glm::vec4;
        // ...

        using Matrix33 = glm::mat3;
        using Matrix44 = glm::mat4;
        // ...

        using Quaternion = glm::quat;


        constinit inline double e = std::numbers::e;
        constinit inline double pi = std::numbers::pi;
        constinit inline double hpi = std::numbers::phi;
        constinit inline double log10e = std::numbers::log10e;
        constinit inline double sqrt2 = std::numbers::sqrt2;

        template<typename T>
        static constexpr T max() noexcept {
            return std::numeric_limits<T>::max();
        }

        template<typename T>
        static constexpr T radians_to_degrees(T radians)
        {
            return radians * (T)(180.0 / pi);
        }

        template<typename T>
        static constexpr T degrees_to_radians(T degrees)
        {
            return degrees * (T)(pi / 180.0);
        }
    }
}
