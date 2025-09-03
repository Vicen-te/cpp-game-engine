
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

// Headers
// Own
#include "../headers/Sound_Component.hpp"

// SDL2
#include <SDL.h>
#include <SDL_mixer.h>


namespace Engine
{

	namespace Components
	{
		Sound_Component::Sound_Component(std::string path)
		{
			sound = Mix_LoadWAV(path.c_str());

			if (not sound)
			{
				SDL_Log("No se ha podido cargar el audio.");
				SDL_Log(SDL_GetError());
			}
		}

		void Sound_Component::play(int chanel, int loops)
		{
			Mix_PlayChannel(chanel, sound, loops);
		}

		void Sound_Component::stop()
		{
			Mix_FreeChunk(sound);
		}
	}

}