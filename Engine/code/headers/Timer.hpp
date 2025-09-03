
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <chrono>


namespace Engine 
{

    class Timer
    {

        using time_point = std::chrono::steady_clock::time_point;
        time_point start_timestamp;

    public:

        Timer()
        {
            reset();
        }

        inline void reset()
        {
            start_timestamp = std::chrono::high_resolution_clock::now();
        }

        template <typename T>
        inline T elapsed_time()
        {
            const auto current_timestamp = std::chrono::high_resolution_clock::now();
            const std::chrono::duration<T> difference = current_timestamp - start_timestamp;
            return difference.count();
        }

    };

}