
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License


#include "../headers/Game_Input_Handler.hpp"

#include <Keyboard.hpp>
#include <Event.hpp>



namespace Game
{
	void Game_Input_Handler::handle(const Message& message)
	{
		// bind axis / keyboard 
		Message new_message;
		if (message.id == std::to_string(EventType::KEYDOWN))
		{
			if (!message.exists(std::to_string(EventType::KEYDOWN))) return;
			new_message.id = message.id;

			switch (message.get<int>(std::to_string(EventType::KEYDOWN)))
			{
			case Keyboard::KEY_W:
			{
				new_message.parameters["Forward"] = -1;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			case Keyboard::KEY_S:
			{
				//new_message.id = "Backward";
				new_message.parameters["Forward"] = 1;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			case Keyboard::KEY_A:
			{
				//new_message.id = "Left";
				new_message.parameters["Right"] = -1;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			case Keyboard::KEY_D:
			{
				new_message.parameters["Right"] = 1;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			case Keyboard::KEY_LSHIFT:
			{
				new_message.parameters["Run"] = 1;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			}
		}
		else if (message.id == std::to_string(EventType::KEYUP))
		{
			if (!message.exists(std::to_string(EventType::KEYUP))) return;
			new_message.id = message.id;

			switch (message.get<int>(std::to_string(EventType::KEYUP)))
			{
			case Keyboard::KEY_W:
			case Keyboard::KEY_S:
			{
				new_message.parameters["Forward"] = 0;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			case Keyboard::KEY_A:
			case Keyboard::KEY_D:
			{
				new_message.parameters["Right"] = 0;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			case Keyboard::KEY_LSHIFT:
			{
				new_message.parameters["Run"] = 0;
				scene->get_message_dispatcher().send(new_message);
				break;
			}
			}
		}
	}

}
