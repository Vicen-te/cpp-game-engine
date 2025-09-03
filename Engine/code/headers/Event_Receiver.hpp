
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "../headers/Event.hpp"

union SDL_Event;

namespace Engine
{

    namespace Events
    {
        class Event_Receiver
        {
            SDL_Event* sdl_event;

        public:

            int pending_events = 0;

        private:

            Event translate_sdl_types();
            int translate_sdl_keyboard_types();
            int translate_sdl_mouse_types();

        public:

            Event_Receiver() = default;
            Event_Receiver(Event& event);
            Event next_event();

        };
    }

}