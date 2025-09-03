
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// INCLUIR CABECERAS DONDE SE DEFINAN TIPOS DE C++ (FUNDAMENTALES, COMPUESTOS)
#include <cstdlib>
#include <cstdint>
#include <cstddef>
#include <initializer_list>

#include "macros.hpp"


namespace Engine
{
    // If not defined
    #ifndef ENGINE_CPP_17_AVAILABLE
        enum byte : uint8_t {};
    #endif
}