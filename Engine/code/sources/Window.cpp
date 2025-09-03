
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Window.hpp"
#include <SDL.h>
#include <SDL_mixer.h>
#include <OpenGL.hpp>

namespace Engine
{
    bool Window::sdl_initialized = false;

    Window::Window(const std::string& title, unsigned width, unsigned height, bool full_screen)
    {
        initialize_sdl();

        Uint32 window_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN;

        if (full_screen) window_flags |= SDL_WINDOW_FULLSCREEN;

        handle = SDL_CreateWindow
        (
            title.c_str(),
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            width,
            height,
            window_flags
        );

        SDL_assert(handle != nullptr);

        initialize_GL(full_screen);
    }

    Window::Window(const std::string& title, unsigned x, unsigned y, unsigned width, unsigned height)
    {
        initialize_sdl();

        handle = SDL_CreateWindow
        (
            title.c_str(),
            x,
            y,
            width,
            height,
            SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN
        );

        SDL_assert(handle != nullptr);

        initialize_GL(false);
    }

    Window::~Window()
    {
        SDL_assert(handle != nullptr);
        SDL_assert(gl_context != nullptr);

        SDL_DestroyWindow(handle);
        SDL_GL_DeleteContext (gl_context);
    }

    unsigned Window::get_width() const
    {
        int width;
        SDL_GetWindowSize(handle, &width, nullptr);
        return unsigned(width);
    }

    unsigned Window::get_height() const
    {
        int height;
        SDL_GetWindowSize(handle, nullptr, &height);
        return unsigned(height);
    }

    bool Window::is_full_screen() const
    {
        Uint32 window_flags = SDL_GetWindowFlags(handle);
        return (window_flags & SDL_WINDOW_FULLSCREEN) != 0;
    }

    void Window::enable_vsync() const
    {
        if (gl_context) SDL_GL_SetSwapInterval(1);
    }

    void Window::disable_vsync() const
    {
        if (gl_context) SDL_GL_SetSwapInterval(0);
    }

    void Window::clear() const
    {
        if (gl_context) glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Window::swap_buffers() const
    {
        if (gl_context) SDL_GL_SwapWindow(handle);
    }

    void Window::initialize_sdl()
    {
        if (not sdl_initialized)
        {
            auto result = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

            sdl_initialized = result == 0;

            SDL_assert(sdl_initialized == true);

            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);


            if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 4096) < 0)
            {
                SDL_Log("No se ha podido inicializar el subsistema de audio.");
                SDL_Log(SDL_GetError());
            }

            atexit(finalize_sdl);
        }
    }

    void Window::initialize_GL(bool full_screen)
    {
        if (handle)
        {
            gl_context = SDL_GL_CreateContext(handle);

            SDL_assert(gl_context != nullptr);

            if (gl_context && glt::initialize_opengl_extensions())
            {
                if (full_screen)
                {
                    SDL_SetWindowFullscreen(handle, SDL_WINDOW_FULLSCREEN_DESKTOP);
                }
            }
        }
    }

    void Window::finalize_sdl()
    {
        // Audio
        Mix_HaltMusic();
        Mix_HaltChannel(-1);
        Mix_CloseAudio();

        // Video
        SDL_Quit();
    }
}