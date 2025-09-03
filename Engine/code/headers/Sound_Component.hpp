
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// C++
#include <string>

// Custom
#include "Audio.hpp"
#include "Component.hpp"

// Forward Declaration3434324
using Sound = struct Mix_Chunk; 


namespace Engine
{
    using namespace Audios;

    namespace Components
    {
        class Sound_Component : public Audio, public Component
        {

            Sound* sound = nullptr;

        public:

            Sound_Component(std::string path);
            ~Sound_Component() = default;

            void play(int chanel = 0, int loops = 0) override;
            void stop() override;

        };

    }

}
