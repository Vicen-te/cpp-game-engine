
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

namespace Engine
{

    namespace Events
    {
        struct Keyboard
        {
            enum Key_Code
            {
                KEY_UNKOWN,

                KEY_RETURN,
                KEY_ESCAPE,
                KEY_BACKSPACE,
                KEY_TAB,
                KEY_SPACE,
                KEY_LSHIFT,

                KEY_A, KEY_B, KEY_C, KEY_D, KEY_E,
                KEY_F, KEY_G, KEY_H, KEY_I, KEY_J,
                KEY_K, KEY_L, KEY_M, KEY_N, KEY_O,
                KEY_P, KEY_Q, KEY_R, KEY_S, KEY_T,
                KEY_U, KEY_V, KEY_W, KEY_X, KEY_Y,
                KEY_Z, 

                KEY_0,
                KEY_1,
                KEY_2,
                KEY_3,
                KEY_4,
                KEY_5,
                KEY_6,
                KEY_7,
                KEY_8,
                KEY_9,

                //...
            } key_code;

        };

        using Key_Code = Keyboard::Key_Code;
    }
   
}