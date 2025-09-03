
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <list>
#include <map>
#include <vector>
#include <string>
#include <memory>

#include "Task.hpp"
#include "Message.hpp"
#include "Message_Listener.hpp"

namespace Engine
{
	namespace Messages
	{
		class Message_Dispatcher : public Task
		{
			std::list< Message > messages;
			// unordered map: código hash. std::hash
			// std::map< std::string, std::list<Message_Listener*>> message_listeners;
			std::vector<Message_Listener*> message_listeners;

		public:

			Message_Dispatcher(unsigned given_priority) : Task(given_priority) {}

			// registar un listener para que sea notificado cuando se envian mensajes con cierto id
			// primer string la clave del mensaje para cada clave del mensaje puede haber n listeners.
			void add(Message_Listener& listener/*, const std::string& message_id*/)
			{
				// message_listeners[message_id].push_back(&listener);
				message_listeners.push_back(&listener);
			}

			// Permite que a un extremo se le envie un mensaje, el que invoca tiene un método al que llamar
			void send(const Message& message)
			{
				messages.push_back(message);
			}

			// Ejecutarlo en el update
			// Código para enviar el mensaje
			void execute(float deltaTime) override
			{
				for (auto& message : messages)
				{
					/*auto& listeners = message_listeners[message.id];
					for (auto& listener : listeners)
					{
						listener->handle(message);
					}*/

					for (auto& listener : message_listeners)
					{
						listener->handle(message);
					}
				}
				messages.clear();
			}
		};
	}
}