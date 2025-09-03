
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Event_Receiver.hpp"

#include "../headers/Keyboard.hpp"
#include "../headers/Event.hpp"
#include <SDL_events.h>


namespace Engine
{

    namespace Events
    {
        Event_Receiver::Event_Receiver(Event& event)
        {
            event = next_event();
        }

        Event Event_Receiver::next_event()
        {
            SDL_Event event;
            pending_events = SDL_PollEvent(&event);
            sdl_event = &event;
            return translate_sdl_types();
        }

        Event Event_Receiver::translate_sdl_types()
        {
            // table of conversion
            switch (sdl_event->type)
            {
            case SDL_QUIT:
                return Event(EventType::QUIT);
            case SDL_KEYDOWN:
                return Event(EventType::KEYDOWN, translate_sdl_keyboard_types());
            case SDL_KEYUP:
                return Event(EventType::KEYUP, translate_sdl_keyboard_types());
            case SDL_MOUSEBUTTONDOWN:
            {
                int mouse = translate_sdl_mouse_types();
                return Event(EventType::MOUSEBUTTONDOWN, mouse);
            }
            case SDL_MOUSEBUTTONUP:
            {
                int mouse = translate_sdl_mouse_types();
                return Event(EventType::MOUSEBUTTONUP, mouse);
            }

            case SDL_MOUSEMOTION:
                return Event(EventType::MOUSEMOTION, (float)sdl_event->motion.x, (float)sdl_event->motion.y);
            }
            return Event(EventType::UNKOWN);
        }

        int Event_Receiver::translate_sdl_keyboard_types()
        {
            switch (sdl_event->key.keysym.sym)
            {
            case SDLK_RETURN:       return Key_Code::KEY_RETURN;
            case SDLK_ESCAPE:       return Key_Code::KEY_ESCAPE;
            case SDLK_BACKSPACE:    return Key_Code::KEY_BACKSPACE;
            case SDLK_TAB:          return Key_Code::KEY_TAB;
            case SDLK_SPACE:        return Key_Code::KEY_SPACE;
            case SDLK_LSHIFT:        return Key_Code::KEY_LSHIFT;

            case SDLK_a:            return Key_Code::KEY_A;
            case SDLK_b:            return Key_Code::KEY_B;
            case SDLK_c:            return Key_Code::KEY_C;
            case SDLK_d:            return Key_Code::KEY_D;
            case SDLK_e:            return Key_Code::KEY_E;
            case SDLK_f:            return Key_Code::KEY_F;
            case SDLK_g:            return Key_Code::KEY_G;
            case SDLK_h:            return Key_Code::KEY_H;
            case SDLK_i:            return Key_Code::KEY_I;
            case SDLK_j:            return Key_Code::KEY_J;
            case SDLK_k:            return Key_Code::KEY_K;
            case SDLK_l:            return Key_Code::KEY_L;
            case SDLK_m:            return Key_Code::KEY_M;
            case SDLK_n:            return Key_Code::KEY_N;
            case SDLK_o:            return Key_Code::KEY_O;
            case SDLK_p:            return Key_Code::KEY_P;
            case SDLK_q:            return Key_Code::KEY_Q;
            case SDLK_r:            return Key_Code::KEY_R;
            case SDLK_s:            return Key_Code::KEY_S;
            case SDLK_t:            return Key_Code::KEY_T;
            case SDLK_u:            return Key_Code::KEY_U;
            case SDLK_v:            return Key_Code::KEY_V;
            case SDLK_w:            return Key_Code::KEY_W;
            case SDLK_x:            return Key_Code::KEY_X;
            case SDLK_y:            return Key_Code::KEY_Y;
            case SDLK_z:            return Key_Code::KEY_Z;

            case SDLK_0:            return Key_Code::KEY_0;
            case SDLK_1:            return Key_Code::KEY_1;
            case SDLK_2:            return Key_Code::KEY_2;
            case SDLK_3:            return Key_Code::KEY_3;
            case SDLK_4:            return Key_Code::KEY_4;
            case SDLK_5:            return Key_Code::KEY_5;
            case SDLK_6:            return Key_Code::KEY_6;
            case SDLK_7:            return Key_Code::KEY_7;
            case SDLK_8:            return Key_Code::KEY_8;
            case SDLK_9:            return Key_Code::KEY_9;
            }

            return Key_Code::KEY_UNKOWN;
        }

        int Event_Receiver::translate_sdl_mouse_types()
        {
            switch (sdl_event->button.button)
            {
            case SDL_BUTTON_LEFT:      return MouseButton::BUTTON_LEFT;
            case SDL_BUTTON_RIGHT:     return MouseButton::BUTTON_RIGHT;
            case SDL_BUTTON_MIDDLE:    return MouseButton::BUTTON_MIDDLE;
            case SDL_BUTTON_X1:        return MouseButton::BUTTON_EXTRA1;
            case SDL_BUTTON_X2:        return MouseButton::BUTTON_EXTRA2;
            }
            return MouseButton::BUTTON_UNKOWN;
        }
    }

}