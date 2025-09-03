
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

// Headers
#include "../headers/Input_Task.hpp"

// Custom
#include "../headers/Event_Receiver.hpp"
#include "../headers/Keyboard.hpp"
#include "../headers/Scene.hpp"


namespace Engine
{
    namespace Tasks
    {
        void Input_Task::send_message(EventType type, int value)
        {
            Message message;
            message.id = std::to_string(type);
            message.parameters[message.id] = value;
            scene->get_message_dispatcher().send(message);
        }

        Message Input_Task::create_message(EventType type)
        {
            Message message;
            message.id = std::to_string(type);
            return message;
        }

        void Input_Task::send_message(Message message)
        {
            scene->get_message_dispatcher().send(message);
        }

        void Input_Task::execute(float deltaTime)
        {
            // Default event
            Event event = Event();

            // Set event
            Event_Receiver event_receiver(event);

            // As long as there are events
            while (event_receiver.pending_events)
            {
                switch (event.type)
                {
                case EventType::QUIT:
                {
                    scene->stop();
                    break;
                }

                case EventType::KEYDOWN:
                {
                    if (event.data.keyboard.key_code == Keyboard::KEY_ESCAPE)
                    {
                        scene->stop();
                    }
                    send_message(event.type, event.data.keyboard.key_code);
                    break;
                }

                case EventType::KEYUP:
                {
                    send_message(event.type, event.data.keyboard.key_code);
                    break;
                }

                case EventType::MOUSEBUTTONDOWN:
                {
                    send_message(event.type, event.data.mouse.button);
                    break;
                }

                case EventType::MOUSEBUTTONUP:
                {
                    send_message(event.type, event.data.mouse.button);
                    break;
                }

                case EventType::MOUSEMOTION:
                {
                    Message message = create_message(event.type);
                    message.parameters["X"] = event.data.mouse.x;
                    message.parameters["Y"] = event.data.mouse.y;
                    send_message(message);
                    break;
                }
                }

                event = event_receiver.next_event();
            }
        }
    }

}