
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/maths.hpp"
#include <btBulletDynamicsCommon.h>
#include "../headers/Hinge_Constraint_3D_Component.hpp"

namespace Engine::Components
{
	Hinge_Constraint_3D_Component::Hinge_Constraint_3D_Component()
	{
		constraint = nullptr;
		world = nullptr;
		body_a = nullptr;
	}

	Hinge_Constraint_3D_Component::~Hinge_Constraint_3D_Component()
	{

	}

	void Hinge_Constraint_3D_Component::set_world(DiscreteDynamicWord* given_world)
	{
		world = given_world;
	}

	void Hinge_Constraint_3D_Component::rotate(float velocity, float motor_impulse)
	{
		//// Habilitar el motor angular de la restricción
		constraint->enableAngularMotor(true, velocity, motor_impulse);
	}

	void Hinge_Constraint_3D_Component::set_limits(float low, float high)
	{
		constraint->setLimit(degrees_to_radians(low), degrees_to_radians(high));
	}

	void Hinge_Constraint_3D_Component::set_limits_radians(float low, float high)
	{
		constraint->setLimit(low, high);
	}

	void Hinge_Constraint_3D_Component::create_constraint(std::shared_ptr<Rigid_Body_3D_Component> rigid_body, Vector3f given_pivot, Vector3f given_axis)
	{
		body_a = rigid_body->get();

		// Definir el punto de anclaje y el eje de giro en el sistema de coordenadas locales del cuerpo
		btVector3 pivotInA(given_pivot.x, given_pivot.y, given_pivot.z);  // Punto de anclaje en bodyA
		btVector3 axisInA(given_axis.x, given_axis.y, given_axis.z);   // Eje de giro en bodyA

		// Crear la restricción de bisagra
		constraint = std::make_shared< HingeConstraint >(*body_a, pivotInA, axisInA);

		// Añadir la restricción al mundo
		world->addConstraint(constraint.get());
	}

	void Hinge_Constraint_3D_Component::create_constraint
	(
		std::shared_ptr<Rigid_Body_3D_Component> given_body_a,
		std::shared_ptr<Rigid_Body_3D_Component> given_body_b,
		Vector3f given_pivot_a,
		Vector3f given_pivot_b,
		Vector3f given_axis_a,
		Vector3f given_axis_b
	)
	{
		body_a = given_body_a->get();
		body_b = given_body_b->get();

		btVector3 pivot_a(given_pivot_a.x, given_pivot_a.y, given_pivot_a.z);
		btVector3 pivot_b(given_pivot_b.x, given_pivot_b.y, given_pivot_b.z);

		btVector3 axis_a(given_axis_a.x, given_axis_a.y, given_axis_a.z);
		btVector3 axis_b(given_axis_b.x, given_axis_b.y, given_axis_b.z);

		// Crear la restricción de bisagra
		constraint = std::make_shared< HingeConstraint >(*body_a, *body_b, pivot_a, pivot_b, axis_a, axis_b);

		

		// Añadir la restricción al mundo
		world->addConstraint(constraint.get());
	}
}
