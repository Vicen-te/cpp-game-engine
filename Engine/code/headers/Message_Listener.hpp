
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Message.hpp"

namespace Engine
{
	namespace Messages
	{
		struct Message_Listener
		{

			virtual void handle(const Message& message) = 0;

		};
	}

}
