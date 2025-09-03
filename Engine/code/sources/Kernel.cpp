
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Kernel.hpp"

#include <iostream>

namespace Engine
{

	void Kernel::run()
	{
		exit = false;

		// llamar al método initialize de todas las tareas
		// maneter en la memoria ram texturas cargadas pero sin descomprimir para que 
		// cuando se llame al método initialize se puedan descomprimir. (descompresión en la memoria de video)

		float frame_duration = 1.f / 60.f;
		timer.reset();

		do
		{
			//std::cout << frame_duration << std::endl;
			execute(tasks, frame_duration);
			// cronometraje, una suficiente estimación para saber cuanto a durado un fotograma es lo que ha durado el anterior.
			frame_duration = timer.elapsed_time<float>();
			timer.reset();
		} while (not exit);

		// SDl_Delay(16);

		// llamar al método finalize de todas las tareas
		finalize(tasks);
	}

}
