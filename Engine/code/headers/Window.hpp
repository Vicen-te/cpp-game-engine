
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// C++
#include <string>

// Forward Declarations
using SDL_GLContext = void *;
using SDL_Window = struct SDL_Window;


namespace Engine
{

    class Window
    {

        static bool sdl_initialized;

        SDL_Window* handle;
        SDL_GLContext gl_context;

    public:

        Window(const std::string& title, unsigned width, unsigned height, bool full_screen = true);
        Window(const std::string& title, unsigned x, unsigned y, unsigned width, unsigned height);

        ~Window();

        unsigned get_width() const;
        unsigned get_height() const;
        bool is_full_screen() const;

        void enable_vsync() const;
        void disable_vsync() const;

        void clear() const;
        void swap_buffers() const;

    private:

        void initialize_GL(bool full_screen);
        static void initialize_sdl();
        static void finalize_sdl();
    };

}

