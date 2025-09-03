
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// ANALIZAR MACROS ESPECÍFICAS DEL COMPILADOR Y CREAR MACROS PROPIAS DEL MOTOR
// PLATAFORMAS
#if not defined __cplusplus

    #error "This engine requires a C++ compiler"

#elif __cplusplus >= 201103L

    #define ENGINE_CPP_11_AVAILABLE

    #if __cplusplus >= 201402L

        #define ENGINE_CPP_14_AVAILABLE

        #if __cplusplus >= 201703L

            #define ENGINE_CPP_17_AVAILABLE

        #endif

    #endif

#endif

#if defined _MSC_VER

    #define ENGINE_MICROSOFT_COMPILER

#elif defined __clang__

    #define ENGINE_CLANG_COMPILER

#endif 

#if defined ENGINE_MICROSOFT_COMPILER

    #if defined _M_ARM || defined _M_ARM64

        #define ENGINE_ARCHITECTURE_ARM

    #else

    #endif

#elif ENGINE_CLANG_COMPILER

#endif