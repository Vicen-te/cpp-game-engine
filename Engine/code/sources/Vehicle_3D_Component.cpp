
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include <btBulletDynamicsCommon.h>
#include <BulletDynamics/Vehicle/btRaycastVehicle.h>
#include "../headers/Vehicle_3D_Component.hpp"

namespace Engine::Components
{
	Vehicle_3D_Component::Vehicle_3D_Component()
	{
		vehicle_raycaster = nullptr;
		world = nullptr;
		vehicle = nullptr;
		tuning = nullptr;
		force = 10.f;
		brake = 10.f;

		// defaults
		wheel_radius = 0.5f;
		wheel_suspension = 0.3f;

		wheel_direction = Vector3f(0, -1, 0);
		wheel_axle = Vector3f(-1, 0, 0);
	}

	Vehicle_3D_Component::~Vehicle_3D_Component()
	{
		delete tuning;
	}

	void Vehicle_3D_Component::set_world(DiscreteDynamicWord* given_world)
	{
		world = given_world;
	}

	void Vehicle_3D_Component::create_vehicle(std::shared_ptr<Rigid_Body_3D_Component> rigid_body)
	{
		tuning = new RaycastVehicle::btVehicleTuning();
		RaycastVehicle::btVehicleTuning& cast_tuning = *static_cast<RaycastVehicle::btVehicleTuning*>(tuning);
		Rigidbody* chassis = rigid_body->get().get();

		vehicle_raycaster = std::shared_ptr<VehicleRaycaster>(new btDefaultVehicleRaycaster(world));
		vehicle = std::shared_ptr<RaycastVehicle>(new RaycastVehicle(cast_tuning, chassis, vehicle_raycaster.get()));
		chassis->setActivationState(DISABLE_DEACTIVATION);

		world->addVehicle(vehicle.get());
	}

	void Vehicle_3D_Component::set_wheel_configuration
	(
		float radius,
		float suspension,
		Vector3f suspension_direction,
		Vector3f given_wheel_axle
	)
	{
		wheel_radius = radius;
		wheel_suspension = suspension;

		wheel_direction = suspension_direction;
		wheel_axle = given_wheel_axle;
	}

	void Vehicle_3D_Component::set_created_wheels_configuration()
	{
		for (int i = 0; i < vehicle->getNumWheels(); ++i) 
		{
			btWheelInfo& wheel = vehicle->getWheelInfo(i);
			wheel.m_suspensionStiffness = 20.0f;
			wheel.m_wheelsDampingRelaxation = 2.3f;
			wheel.m_wheelsDampingCompression = 4.4f;
			wheel.m_frictionSlip = 1000.0f;
			wheel.m_rollInfluence = 0.1f;
		}
	}

	void Vehicle_3D_Component::add_wheel(Vector3f given_connection_point, bool isFrontWheel)
	{
		RaycastVehicle::btVehicleTuning& cast_tuning = *static_cast<RaycastVehicle::btVehicleTuning*>(tuning);

		btScalar btwheel_radius = wheel_radius;
		btScalar btsuspension_rest_length = wheel_suspension;

		btVector3 btwheel_direction(wheel_direction.x, wheel_direction.y, wheel_direction.z); // La dirección de la suspensión
		btVector3 btwheel_axle(wheel_axle.x, wheel_axle.y, wheel_axle.z); // El eje de la rueda

		btVector3 connection_point = btVector3(given_connection_point.x, given_connection_point.y, given_connection_point.z);
		vehicle->addWheel(connection_point, btwheel_direction, btwheel_axle, btsuspension_rest_length, btwheel_radius, cast_tuning, isFrontWheel);
	}

	void Vehicle_3D_Component::active_engine()
	{
		for (int i = 0; i < vehicle->getNumWheels(); ++i) {
			// Obtener la información de la rueda
			btWheelInfo& wheel = vehicle->getWheelInfo(i);

			// Aplicar fuerza de motor y freno
			wheel.m_engineForce = force;
			wheel.m_brake = 0.0f;

			// Actualizar la rueda
			vehicle->applyEngineForce(wheel.m_engineForce, i);
			vehicle->setBrake(wheel.m_brake, i);
		}
	}

	void Vehicle_3D_Component::stop_engine()
	{
		for (int i = 0; i < vehicle->getNumWheels(); ++i) {
			// Obtener la información de la rueda
			btWheelInfo& wheel = vehicle->getWheelInfo(i);

			// Aplicar fuerza de motor y freno
			wheel.m_engineForce = 0.0f;
			wheel.m_brake = brake;

			// Actualizar la rueda
			vehicle->applyEngineForce(wheel.m_engineForce, i);
			vehicle->setBrake(wheel.m_brake, i);
		}
	}

	void Vehicle_3D_Component::set_steer_angle_wheels(float steer_angle)
	{
		vehicle->setSteeringValue(steer_angle, 0);
		vehicle->setSteeringValue(steer_angle, 1);
		vehicle->setSteeringValue(steer_angle, 2);
		vehicle->setSteeringValue(steer_angle, 3);
	}

	void Vehicle_3D_Component::set_steer_angle_wheels(float wheel_1, float wheel_2, float wheel_3, float wheel_4)
	{
		vehicle->setSteeringValue(wheel_1, 0);
		vehicle->setSteeringValue(wheel_2, 1);
		vehicle->setSteeringValue(wheel_3, 2);
		vehicle->setSteeringValue(wheel_4, 3);
	}

	void Vehicle_3D_Component::set_engine_force(float given_force)
	{
		force = given_force;
	}

	void Vehicle_3D_Component::set_engine_brake(float given_brake)
	{
		brake = given_brake;
	}

	void Vehicle_3D_Component::update(float deltaTime)
	{
		vehicle->updateVehicle(deltaTime);
	}

}