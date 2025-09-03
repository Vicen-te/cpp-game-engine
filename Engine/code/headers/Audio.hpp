
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once


namespace Engine
{

    namespace Audios
    {
        struct Audio
        {
            virtual void play(int, int) = 0;
            virtual void stop() = 0;
            virtual ~Audio() = default;
        };
    }

}
