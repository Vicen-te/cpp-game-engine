
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Message_Listener.hpp>
#include <Message.hpp>
#include <Scene.hpp>

using namespace Engine;

namespace Game
{

	class Game_Input_Handler : public Component, public Message_Listener
	{

		Scene* scene;

	public:

		inline void set_scene(Scene * const given_scene)
		{
			scene = given_scene;
		}

		void handle(const Message& message) override;

	};

}
