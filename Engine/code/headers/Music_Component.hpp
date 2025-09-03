
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// C++
#include <string>

// Custom
#include "Audio.hpp"
#include "Component.hpp"

// Forward Declaration
using Music = struct _Mix_Music;


namespace Engine
{
    using namespace Audios;

    namespace Components
    {
        class Music_Component : public Audio, public Component
        {

            Music* music = nullptr;

        public:

            Music_Component(std::string path);
            ~Music_Component() = default;

            void play(int loops = -1, int fading_ms = 0) override;
            void stop() override;

        };

    }

}