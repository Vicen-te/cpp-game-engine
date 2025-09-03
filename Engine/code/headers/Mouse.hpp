
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

namespace Engine
{

    namespace Events
    {
        struct Mouse
        {
            enum Button
            {
                BUTTON_UNKOWN,

                BUTTON_LEFT,
                BUTTON_RIGHT,
                BUTTON_MIDDLE,
                BUTTON_EXTRA1,
                BUTTON_EXTRA2,

                //...
            } button;

            float x, y;
        };

        using MouseButton = Mouse::Button;
    }

}
