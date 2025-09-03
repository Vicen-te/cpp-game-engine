
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once 

// Headers
// C++
#include <list>
#include <memory>

// Custom
#include "Audio.hpp"


namespace Engine
{

	namespace Audios
	{

		class Audio_Manager
		{

			std::list<std::shared_ptr<Audio>> audios;

		public:

			template <typename T>
			inline void add_audio(std::shared_ptr<T> derived_audio)
			{
				auto audio = std::static_pointer_cast<Audio>(derived_audio);
				audios.push_back(audio);
			}

			inline void stop()
			{
				for (auto& audio : audios)
				{
					audio->stop();
				}
			}

		};

	}

}
