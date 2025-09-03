
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include <btBulletDynamicsCommon.h>
//#include <BulletCollision/CollisionDispatch/btGhostObject.h>
#include "../headers/Entity.hpp"

namespace Engine::Components
{
    std::shared_ptr<SphereShape> Rigid_Body_3D_Component::create_sphere(std::shared_ptr<Body_3D_Shape> given_shape)
    {
        std::shared_ptr<Sphere_3D_Shape> given_sphere_shape = std::dynamic_pointer_cast<Sphere_3D_Shape>(given_shape);
        
        // default
        std::shared_ptr<SphereShape> sphere_shape = std::make_shared<SphereShape>(given_sphere_shape->radius);

        return sphere_shape;
    }

    std::shared_ptr<BoxShape> Rigid_Body_3D_Component::create_box(std::shared_ptr<Body_3D_Shape> given_shape)
    {

        std::shared_ptr<Box_3D_Shape> given_box_shape = std::dynamic_pointer_cast<Box_3D_Shape>(given_shape);

        // default
        std::shared_ptr<BoxShape> box_shape = std::make_shared<BoxShape>
        (btVector3(given_box_shape->dimension.x, given_box_shape->dimension.y, given_box_shape->dimension.z) );

        return box_shape;
    }

    Rigid_Body_3D_Component::Rigid_Body_3D_Component()
	{
		// default
		motion_state = std::make_shared< btDefaultMotionState >();
		shape = nullptr;
		body = nullptr;
		mass = 0;
		type = Type::Static;
	}

	Rigid_Body_3D_Component::~Rigid_Body_3D_Component()
	{
		shape.reset();
		body.reset();
		motion_state.reset();
	}

	void Rigid_Body_3D_Component::set_owner(Entity* entity)
	{
		body->setUserPointer(entity);
	}

	Entity* Rigid_Body_3D_Component::get_owner()
	{
		return static_cast<Entity*>(body->getUserPointer());
	}

	void Rigid_Body_3D_Component::set_world(DiscreteDynamicWord* given_world)
	{
		world = given_world;
	}

	void Rigid_Body_3D_Component::set_type(Type given_type)
	{
		if (!body)
		{
			type = given_type;
			return;
		}

		btVector3 local_inertia(0, 0, 0);

		// Eliminar las configuraciones del tipo actual
		switch (type)
		{
			case Engine::Components::Rigid_Body_3D_Component::Static:
			{
				body->setCollisionFlags(body->getCollisionFlags() & ~btCollisionObject::CF_STATIC_OBJECT);
				break;
			}
			case Engine::Components::Rigid_Body_3D_Component::Kinematic:
			{
				body->setCollisionFlags(body->getCollisionFlags() & ~btCollisionObject::CF_KINEMATIC_OBJECT);
				break;
			}
			case Engine::Components::Rigid_Body_3D_Component::Dynamic:
			{
				body->setCollisionFlags(body->getCollisionFlags() & ~btCollisionObject::CF_DYNAMIC_OBJECT);
				break;
			}
			case Engine::Components::Rigid_Body_3D_Component::Trigger:
			{
				body->setCollisionFlags(body->getCollisionFlags() & ~btCollisionObject::CF_NO_CONTACT_RESPONSE);
				break;
			}
		}

		// Configurar para el tipo dado
		switch (given_type)
		{
			case Engine::Components::Rigid_Body_3D_Component::Static:
			{
				body->setMassProps(0.0f, local_inertia); // Masa cero para estático
				
				body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_STATIC_OBJECT);

				body->updateInertiaTensor();

				body->setActivationState(DISABLE_SIMULATION); // Desactivar la simulación
				break;
			}
			case Engine::Components::Rigid_Body_3D_Component::Kinematic:
			{
				body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);

				body->setActivationState(DISABLE_DEACTIVATION); // Evitar que se desactive

				break;
			}
			case Engine::Components::Rigid_Body_3D_Component::Dynamic:
			{
				body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_DYNAMIC_OBJECT);
				body->getCollisionShape()->calculateLocalInertia(body_shape->mass, local_inertia);

				body->setMassProps(mass, local_inertia);
				
				body->updateInertiaTensor();

				body->forceActivationState(ACTIVE_TAG); // Activar objeto
				body->activate(true);

				break;
			}
			case Engine::Components::Rigid_Body_3D_Component::Trigger:
			{
				// Establecer la masa a cero para que el objeto no sea afectado por la física
				body->setMassProps(0.0f, local_inertia);

				// Establecer las banderas de colisión para un trigger
				body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_NO_CONTACT_RESPONSE);

				// Desactivar la simulación física del objeto
				body->setActivationState(DISABLE_SIMULATION);
				break;
			}
		}

		type = given_type;
	}

	void Rigid_Body_3D_Component::set_mass(float given_mass)
	{
		mass = given_mass;

		if (!body) return;
		body->setMassProps(given_mass, btVector3(0, 0, 0));
		body->updateInertiaTensor();
	}

	void Rigid_Body_3D_Component::update_to_world()
	{
		world->updateSingleAabb(body.get());
	}

	void Rigid_Body_3D_Component::create_collision_shape()
	{
		if(body) world->removeRigidBody(body.get());


		btRigidBody::btRigidBodyConstructionInfo info(mass, motion_state.get(), shape.get());
		body = std::make_shared<btRigidBody>(info);

		set_type(type);

		//restitution etc.
		//body->setRestitution(1.0);

		world->addRigidBody(body.get());
		set_owner(owner);
	}

	void Rigid_Body_3D_Component::create_shape(std::shared_ptr<Body_3D_Shape> given_shape)
	{
		// defualt parameters - creo que se pueden crear en otro lugar
		//shape_def.density = given_shape->density;
		//shape_def.restitution = given_shape->restitution;
		//shape_def.restitutionThreshold = given_shape->restitutionThreshold;
		//shape_def.friction = given_shape->friction;
		//shape_def.isSensor = given_shape->trigger;
		//shape_def.filter.categoryBits = given_shape->flag;
		//shape_def.filter.maskBits = given_shape->colide_flag;

		body_shape = given_shape;

		// select
		switch (given_shape->get_type())
		{
			case Body_3D_Shape::Type::sphere:
			{
				shape = create_sphere(given_shape);
				break;
			}

			case Body_3D_Shape::Type::box:
			{
				shape = create_box(given_shape);
				break;
			}
		}

		if (shape)
		{
			btVector3 inertia(0, 0, 0);
			shape->calculateLocalInertia(given_shape->mass, inertia);

			create_collision_shape();
		}
	}

	void Rigid_Body_3D_Component::apply_impulse(Vector3f given_impulse)
	{
		// Vector de impulso (cambiar según la dirección deseada)
		btVector3 impulse(given_impulse.x, given_impulse.y, given_impulse.z);

		// Aplicar el impulso al centro del cuerpo rígido
		body->applyCentralImpulse(impulse);
	}

	void Rigid_Body_3D_Component::clear_forces()
	{
		// Resetear la velocidad lineal
		body->setLinearVelocity(btVector3(0, 0, 0));

		// Resetear la velocidad angular
		body->setAngularVelocity(btVector3(0, 0, 0));

		// Para asegurarse de que los cambios tengan efecto inmediato
		body->clearForces();
	}

	std::tuple<Vector3f, Vector3f> Rigid_Body_3D_Component::get_transform()
	{
		btTransform bt_transform;
		bt_transform.setIdentity();

		motion_state->getWorldTransform(bt_transform);

		// position
		btVector3 bt_position = bt_transform.getOrigin();
		Vector3f position(bt_position.x(), bt_position.y(), bt_position.z());

		// rotation
		Vector3f rotation;
		bt_transform.getRotation().getEulerZYX(rotation.z, rotation.y, rotation.x);

		return std::tuple<Vector3f, Vector3f>(position, rotation);
	}

	Vector3f Rigid_Body_3D_Component::get_position()
	{
		if(body)
		{
			// Get world postion
			btVector3 bt_position = body->getWorldTransform().getOrigin();
			return Vector3f(bt_position.x(), bt_position.y(), bt_position.z());
		}

		btTransform bt_transform;
		bt_transform.setIdentity();

		motion_state->getWorldTransform(bt_transform);

		// position
		btVector3 bt_position = bt_transform.getOrigin();
		return Vector3f(bt_position.x(), bt_position.y(), bt_position.z());
	}

	Vector3f Rigid_Body_3D_Component::get_rotation()
	{
		btTransform bt_transform;
		motion_state->getWorldTransform(bt_transform);

		// rotation
		Vector3f rotation;
		bt_transform.getRotation().getEulerZYX(rotation.z, rotation.y, rotation.x);

		return rotation;
	}

	Vector3f Rigid_Body_3D_Component::get_precise_rotation()
	{
		btTransform bt_transform;
		motion_state->getWorldTransform(bt_transform);

		float pitch, roll, yaw;

		// Normalizar el quaternion para asegurarse de que es válido
		btQuaternion normalizedQuat = bt_transform.getRotation().normalized();

		// Convertir quaternion a matriz de rotación
		btMatrix3x3 rotMatrix(normalizedQuat);

		// Obtener elementos individuales de la matriz de rotación
		float m00 = rotMatrix.getRow(0).getX();
		float m01 = rotMatrix.getRow(0).getY();
		float m02 = rotMatrix.getRow(0).getZ();
		float m10 = rotMatrix.getRow(1).getX();
		float m11 = rotMatrix.getRow(1).getY();
		float m12 = rotMatrix.getRow(1).getZ();
		float m20 = rotMatrix.getRow(2).getX();
		float m21 = rotMatrix.getRow(2).getY();
		float m22 = rotMatrix.getRow(2).getZ();

		// Calcular ángulos de Euler
		// Pitch (rotación en x)
		pitch = std::asin(-m12); // asin devuelve el angulo en radianes

		// Yaw (rotación en y)
		if (std::abs(m12) < 0.99999) { // Evitar divisiones por cero
			yaw = std::atan2(m02, m22);
		}
		else {
			yaw = std::atan2(-m20, m00);
		}

		// Roll (rotación en z)
		if (std::abs(m12) < 0.99999) { // Evitar divisiones por cero
			roll = std::atan2(m10, m11);
		}
		else {
			roll = 0.0; // Puede elegir un valor predeterminado si no se puede calcular correctamente
		}

		return Vector3f(pitch, yaw, roll);
	}

	Vector3f Rigid_Body_3D_Component::get_rotation_degrees()
	{
		Vector3f current_rotaiton = get_rotation();

		Vector3f rotation;
		rotation.x = radians_to_degrees(current_rotaiton.x);
		rotation.y = radians_to_degrees(current_rotaiton.y);
		rotation.z = radians_to_degrees(current_rotaiton.z);

		return rotation;
	}

	Vector3f Rigid_Body_3D_Component::get_precise_rotation_degrees()
	{
		Vector3f current_rotaiton = get_precise_rotation();

		Vector3f rotation;
		rotation.x = radians_to_degrees(current_rotaiton.x);
		rotation.y = radians_to_degrees(current_rotaiton.y);
		rotation.z = radians_to_degrees(current_rotaiton.z);

		return rotation;
	}

	float Rigid_Body_3D_Component::get_mass()
	{
		return body->getMass();
	}

	void Rigid_Body_3D_Component::enable_gravity(bool enable)
	{
		enable ? body->setGravity(world->getGravity()) : body->setGravity(btVector3(0, 0, 0));
	}

	void Rigid_Body_3D_Component::set_always_active(bool enable)
	{
		enable ? body->setActivationState(DISABLE_DEACTIVATION) : body->setActivationState(ACTIVE_TAG);
	}

	void Rigid_Body_3D_Component::set_angular_velocity(Vector3f angular_velocity)
	{
		body->setAngularVelocity(btVector3(angular_velocity.x, angular_velocity.y, angular_velocity.z));
	}

	void Rigid_Body_3D_Component::set_linear_velocity(Vector3f linear_velocity)
	{
		body->setLinearVelocity(btVector3(linear_velocity.x, linear_velocity.y, linear_velocity.z));
	}

	void Rigid_Body_3D_Component::set_damping(float linear, float angular)
	{
		// Aplicar damping lineal y angular
		body->setDamping(linear, angular);
	}

	void Rigid_Body_3D_Component::set_collision_flags(int flags)
	{
		// Asignar grupos de colisión
		//world->addCollisionObject(body.get(), group, mask);
		body->setCollisionFlags(flags);
	}

	void Rigid_Body_3D_Component::set_position_with_body(Vector3f position)
	{
		btTransform bt_transform;

		// Set position
		bt_transform.setOrigin(btVector3(position.x, position.y, position.z));

		// Get rotation
		bt_transform.setRotation(body->getWorldTransform().getRotation());

		// Actualizar el estado de movimiento para reflejar la nueva transformación
		body->setWorldTransform(bt_transform);
	}

	void Rigid_Body_3D_Component::set_position(Vector3f position)
	{
		if (body)
		{
			set_position_with_body(position);
			return;
		}

		// Set position
		btVector3 bt_position(position.x, position.y, position.z);

		// Get rotation
		btTransform bt_current_transform;

		motion_state->getWorldTransform(bt_current_transform);
		btQuaternion rotation = bt_current_transform.getRotation();

		// Set transform
		btTransform bt_transform;
		bt_transform.setIdentity();
		bt_transform.setRotation(rotation);
		bt_transform.setOrigin(bt_position);

		// Set world transform
		motion_state->setWorldTransform(bt_transform);
		//body->getMotionState()->setWorldTransform(bt_transform);
	}

	void Rigid_Body_3D_Component::set_rotation_with_current_position(Vector3f rotation)
	{
		// Get position
		btTransform bt_current_transform;
		bt_current_transform.setIdentity();

		motion_state->getWorldTransform(bt_current_transform);
		btVector3 bt_position = bt_current_transform.getOrigin();

		// Set rotation
		float radians_x = rotation.x * (float)(std::numbers::pi / 180);
		float radians_y = rotation.y * (float)(std::numbers::pi / 180);
		float radians_z = rotation.z * (float)(std::numbers::pi / 180);
		btQuaternion bt_rotation;
		bt_rotation.setEulerZYX(radians_z, radians_y, radians_x);

		// Set transform
		btTransform bt_transform;
		bt_transform.setIdentity();
		bt_transform.setRotation(bt_rotation);
		bt_transform.setOrigin(bt_position);

		// Set world transform
		motion_state->setWorldTransform(bt_transform);
		//body->getMotionState()->setWorldTransform(bt_transform);
	}

	void Rigid_Body_3D_Component::set_rotation_radians(Vector3f rotation)
	{
		btTransform transform = body->getCenterOfMassTransform();

		// Crear el cuaternión utilizando los ángulos en radianes
		btQuaternion quaternion;
		quaternion.setEulerZYX(rotation.z, rotation.y, rotation.x);

		// Aplicar la nueva rotación
		transform.setRotation(quaternion);

		body->setCenterOfMassTransform(transform);
	}

	void Rigid_Body_3D_Component::set_transform(Vector3f position, Vector3f rotation)
	{
		// Set position
		btVector3 bt_position(position.x, position.y, position.z);

		// Set rotation
		float radians_x = rotation.x * (float)(std::numbers::pi / 180);
		float radians_y = rotation.y * (float)(std::numbers::pi / 180);
		float radians_z = rotation.z * (float)(std::numbers::pi / 180);
		btQuaternion bt_rotation;
		bt_rotation.setEulerZYX(radians_z, radians_y, radians_x);

		// Set transform
		btTransform bt_transform;
		bt_transform.setIdentity();
		bt_transform.setRotation(bt_rotation);
		bt_transform.setOrigin(bt_position);

		// Set world transform
		motion_state->setWorldTransform(bt_transform);
		//body->getMotionState()->setWorldTransform(bt_transform);
	}

	void Rigid_Body_3D_Component::set_transform_radians(Vector3f position, Vector3f rotation)
	{
		// Set position
		btVector3 bt_position(position.x, position.y, position.z);

		// Set rotation
		btQuaternion bt_rotation;
		bt_rotation.setEulerZYX(rotation.z, rotation.y, rotation.x);

		// Set transform
		btTransform bt_transform;
		bt_transform.setIdentity();
		bt_transform.setRotation(bt_rotation);
		bt_transform.setOrigin(bt_position);

		// Set world transform
		motion_state->setWorldTransform(bt_transform);
	}

	void Rigid_Body_3D_Component::add_transform(Vector3f position, Vector3f rotation)
	{
		// Get world transform
		btTransform bt_current_transform;
		bt_current_transform.setIdentity();
		motion_state->setWorldTransform(bt_current_transform);

		// Set position
		btVector3 bt_position(position.x, position.y, position.z);

		// Set rotation
		float radians_x = rotation.x * (float)(std::numbers::pi / 180);
		float radians_y = rotation.y * (float)(std::numbers::pi / 180);
		float radians_z = rotation.z * (float)(std::numbers::pi / 180);
		btQuaternion bt_rotation;
		bt_rotation.setEulerZYX(radians_z, radians_y, radians_x);

		// Set transform
		btTransform bt_transform;
		bt_transform.setIdentity();
		bt_transform.setRotation(bt_rotation + bt_current_transform.getRotation());
		bt_transform.setOrigin(bt_position + bt_current_transform.getOrigin());

		// Set world transform
		motion_state->setWorldTransform(bt_transform);
		//body->getMotionState()->setWorldTransform(bt_transform);
	}
}
