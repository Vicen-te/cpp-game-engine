
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

// Headers
// Own
#include "../headers/Music_Component.hpp"

// SDL2
#include <SDL.h>
#include <SDL_mixer.h>


namespace Engine
{

	namespace Components
	{

		Music_Component::Music_Component(std::string path)
		{
			music = Mix_LoadMUS(path.c_str());

			if (not music)
			{
				SDL_Log("No se ha podido cargar el audio.");
				SDL_Log(SDL_GetError());
			}
		}

		void Music_Component::play(int loops, int fading_ms)
		{
			Mix_FadeInMusic(music, loops, fading_ms);
		}

		void Music_Component::stop()
		{
			Mix_FreeMusic(music);
		}

	}

}