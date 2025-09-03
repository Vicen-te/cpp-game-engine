
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Keyboard.hpp"
#include "Mouse.hpp"

namespace Engine
{
    namespace Events
    {

        struct Event
        {
            enum Type
            {
                UNKOWN,

                QUIT = 0x100,

                KEYDOWN = 0x300,
                KEYUP,

                MOUSEBUTTONDOWN = 0x400,
                MOUSEBUTTONUP,
                MOUSEMOTION
            } type;

            union Data
            {
                Keyboard keyboard;
                Mouse mouse;
            } data;

            Event() = default;

            // Quit
            Event(Type given_type) : type(given_type), data() {}

            // Keyboard & Mouse
            Event(Type given_type, int code) : type(given_type)
            {
                if (given_type == KEYDOWN || given_type == KEYUP)
                    data.keyboard.key_code = Key_Code(code);
                else if (given_type == MOUSEBUTTONDOWN || given_type == MOUSEBUTTONUP)
                    data.mouse.button = MouseButton(code);
                else
                    data.keyboard.key_code = Key_Code::KEY_UNKOWN;
            }

            // Mouse
            Event(Type given_type, float x, float y) : type(given_type)
            {
                data.mouse.x = x;
                data.mouse.y = y;
            }
        };

        using EventType = Event::Type;
        using EventData = Event::Data;

    }
}
