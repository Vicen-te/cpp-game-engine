
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include <btBulletDynamicsCommon.h>
#include <BulletDynamics/ConstraintSolver/btGeneric6DofConstraint.h>
#include "../headers/Generic_Constraint_3D_Component.hpp"

namespace Engine::Components
{

	Generic_Constraint_3D_Component::Generic_Constraint_3D_Component()
	{
		constraint = nullptr;
		world = nullptr;
		body_a = nullptr;
		body_b = nullptr;
	}

	Generic_Constraint_3D_Component::~Generic_Constraint_3D_Component()
	{

	}

	void Generic_Constraint_3D_Component::set_world(DiscreteDynamicWord* given_world)
	{
		world = given_world;
	}

	void Generic_Constraint_3D_Component::set_rotation(Vector3f given_rotation)
	{
		btTransform transform = body_b->getCenterOfMassTransform();

		// convert 
		given_rotation.x = degrees_to_radians(given_rotation.x);
		given_rotation.y = degrees_to_radians(given_rotation.y);
		given_rotation.z = degrees_to_radians(given_rotation.z);

		// Limitar la rotacion.
		Vector3f rotation = given_rotation;

		// x axis
		if (given_rotation.x > upper_limit_rotation.x)      rotation.x = upper_limit_rotation.x;
		else if (given_rotation.x < lower_limit_rotation.x) rotation.x = lower_limit_rotation.x;

		// y axis
		if (given_rotation.y > upper_limit_rotation.y)      rotation.y = upper_limit_rotation.y;
		else if (given_rotation.y < lower_limit_rotation.y) rotation.y = lower_limit_rotation.y;

		// z axis
		if (given_rotation.z > upper_limit_rotation.z)      rotation.z = upper_limit_rotation.z;
		else if (given_rotation.z < lower_limit_rotation.z) rotation.z = lower_limit_rotation.z;

		// Crear el cuaternión utilizando los ángulos en radianes
		btQuaternion quaternion;
		quaternion.setEulerZYX(rotation.z, rotation.y, rotation.x);

		// Aplicar la nueva rotación
		transform.setRotation(quaternion);

		body_b->setCenterOfMassTransform(transform);
	}

	void Generic_Constraint_3D_Component::set_rotation_radians(Vector3f given_rotation)
	{
		btTransform transform = body_b->getCenterOfMassTransform();

		// Limitar la rotacion.
		Vector3f rotation = given_rotation;

		// x axis
		if (given_rotation.x > upper_limit_rotation.x)      rotation.x = upper_limit_rotation.x;
		else if (given_rotation.x < lower_limit_rotation.x) rotation.x = lower_limit_rotation.x;

		// y axis
		if (given_rotation.y > upper_limit_rotation.y)      rotation.y = upper_limit_rotation.y;
		else if (given_rotation.y < lower_limit_rotation.y) rotation.y = lower_limit_rotation.y;

		// z axis
		if (given_rotation.z > upper_limit_rotation.z)      rotation.z = upper_limit_rotation.z;
		else if (given_rotation.z < lower_limit_rotation.z) rotation.z = lower_limit_rotation.z;

		// Crear el cuaternión utilizando los ángulos en radianes
		btQuaternion quaternion;
		quaternion.setEulerZYX(rotation.z, rotation.y, rotation.x);

		// Aplicar la nueva rotación
		transform.setRotation(quaternion);

		body_b->setCenterOfMassTransform(transform);
	}

	void Generic_Constraint_3D_Component::update_limits(Vector3f given_rotation)
	{
		// Crear el cuaternión utilizando los ángulos en radianes
		btQuaternion rotation;
		rotation.setEulerZYX(given_rotation.z, given_rotation.y, given_rotation.x);

		btVector3 lowerLimits(lower_limit_rotation.x, rotation.getY() - lower_limit_rotation.y, lower_limit_rotation.z);
		btVector3 upperLimits(lower_limit_rotation.x, rotation.getY() + lower_limit_rotation.y, lower_limit_rotation.z);

		constraint->setAngularLowerLimit(lowerLimits);
		constraint->setAngularUpperLimit(upperLimits);
	}

	void Generic_Constraint_3D_Component::create_constraint
	(
		std::shared_ptr<Rigid_Body_3D_Component> rb_a, 
		std::shared_ptr<Rigid_Body_3D_Component> rb_b,
		Vector3f origin_a, 
		Vector3f origin_b
	)
	{
		// Crear el constraint con btGeneric6DofConstraint
		btTransform local_a, local_b;
		local_a.setIdentity();
		local_b.setIdentity();

		// Punto de anclaje (puede ajustarse según sea necesario)
		local_a.setOrigin(btVector3(origin_a.x, origin_a.y, origin_a.z));
		local_b.setOrigin(btVector3(origin_b.x, origin_b.y, origin_b.z));

		body_a = rb_a->get();
		body_b = rb_b->get();

		btRigidBody& btrb_a = *body_a.get();
		btRigidBody& btrb_b = *body_b.get();

		constraint = std::make_shared<btGeneric6DofConstraint>(btrb_a, btrb_b, local_a, local_b, false);

		//Vector3f upper_limit_constraint(degrees_to_radians(10.0f), degrees_to_radians(90.f), degrees_to_radians(1.f));
		//Vector3f lower_limit_constraint(-upper_limit_constraint.x, -upper_limit_constraint.y, -upper_limit_constraint.z);

		//set_angular_limits(upper_limit_constraint, lower_limit_constraint);
		//set_translation_limits(Vector3f(0), Vector3f(0));

		world->addConstraint(constraint.get());
	}

	void Generic_Constraint_3D_Component::set_angular_limits(Vector3f given_lower_limit_rotation, Vector3f given_upper_limit_rotation)
	{
		// Limitar las rotaciones
		lower_limit_rotation = given_lower_limit_rotation;
		upper_limit_rotation = given_upper_limit_rotation;

		btVector3 btlower_limit_rotation(given_lower_limit_rotation.x, given_lower_limit_rotation.y, given_lower_limit_rotation.z);
		btVector3 btupper_limit_rotation(given_upper_limit_rotation.x, given_upper_limit_rotation.y, given_upper_limit_rotation.z);
		constraint->setAngularLowerLimit(btlower_limit_rotation);
		constraint->setAngularUpperLimit(btupper_limit_rotation);
	}

	void Generic_Constraint_3D_Component::set_translation_limits(Vector3f given_lower_limit_translation, Vector3f given_upper_limit_translation)
	{
		// Limitar las traslaciones
		btVector3 btlower_limit_translation(given_lower_limit_translation.x, given_lower_limit_translation.y, given_lower_limit_translation.z);
		btVector3 btupper_limit_translation(given_upper_limit_translation.x, given_upper_limit_translation.y, given_upper_limit_translation.z);
		constraint->setLinearLowerLimit(btlower_limit_translation);
		constraint->setLinearUpperLimit(btupper_limit_translation);
	}

}