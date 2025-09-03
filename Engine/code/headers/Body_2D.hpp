
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <string>

// Forward Declarations
struct b2BodyDef;
class b2Body;

namespace Engine
{
    namespace Components
    {
        using Other_Body = b2Body;
        using Other_Body_Def = b2Body;

        class Body_2D
        {

        private:

            Other_Body* body;

        public:

            Body_2D(Other_Body* other_body);
            ~Body_2D() = default;

            Other_Body* get() const;
            std::string get_owner_id();

        };
    }

}
