
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include <btBulletDynamicsCommon.h>
#include "../headers/Slider_Constraint_3D_Component.hpp"

namespace Engine::Components
{

	Slider_Constraint_3D_Component::Slider_Constraint_3D_Component()
	{
		constraint = nullptr;
		world = nullptr;
		body = nullptr;
	}

    void Slider_Constraint_3D_Component::reset()
    {
        body.reset();
        constraint.reset();
        world = nullptr;
    }

    void Slider_Constraint_3D_Component::set_forward_axis(btTransform& transform, const Vector3f& forward_axis)
    {
        if (forward_axis.x)
        {
            transform.getBasis().setValue
            (
                1, 0, 0,
                0, 1, 0,
                0, 0, 1
            );
        }
        else if (forward_axis.z)
        {
            transform.getBasis().setValue
            (
                0, 0, 1,
                0, 1, 0,
                1, 0, 0
            );
        }
        else if (forward_axis.y)
        {
            transform.getBasis().setValue
            (
                0, 1, 0,
                1, 0, 0,
                0, 0, 1
            );
        }
    }

	Slider_Constraint_3D_Component::~Slider_Constraint_3D_Component()
	{
        
	}

	void Slider_Constraint_3D_Component::set_world(DiscreteDynamicWord* given_world)
	{
		world = given_world;
	}

	void Slider_Constraint_3D_Component::create_constraint(std::shared_ptr<Rigid_Body_3D_Component> rigid_body, Vector3f plataform_origin, float lower_limit, float upper_limit, Vector3f forward_axis)
	{
        btTransform frame;
        frame = btTransform::getIdentity();

        // Definir la posición de anclaje en el cuerpo A (plataforma)
        frame.setOrigin(btVector3(plataform_origin.x, plataform_origin.y, plataform_origin.z));

        // set axis
        set_forward_axis(frame, forward_axis);

		body = rigid_body->get();

        // Crear el constraint slider
        constraint = std::make_shared<btSliderConstraint>(*body, frame, true);

        // Establecer límites de movimiento en el eje 
        constraint->setLowerLinLimit(lower_limit);  // Límite inferior
        constraint->setUpperLinLimit(upper_limit);   // Límite superior
        constraint->setLowerAngLimit(-0.1f);
        constraint->setUpperAngLimit(0.1f);
   
        //constraint->setSoftnessDirLin(0.1);  // Reducir la suavidad lineal si hay oscilaciones
        //constraint->setRestitutionDirLin(0.0);  // Sin restitución lineal para evitar rebotes
        //constraint->setDampingDirLin(0.5);  // Aplicar un damping lineal para reducir oscilaciones

        // Añadir el constraint al mundo de Bullet
        world->addConstraint(constraint.get());
	}

	void Slider_Constraint_3D_Component::move(Vector3f linear_velocity_magnitud)
	{
        // Determinar la dirección de la fuerza
        btVector3 linear_velocity = btVector3(linear_velocity_magnitud.x, linear_velocity_magnitud.y, linear_velocity_magnitud.z);

        // Aplicar la fuerza
        body->setLinearVelocity(linear_velocity);
	}

    bool Slider_Constraint_3D_Component::has_reach_upper_limit_x()
    {
        return body->getCenterOfMassPosition().getX() >= constraint->getUpperLinLimit();
    }

    bool Slider_Constraint_3D_Component::has_reach_lower_limit_x()
    {
        return body->getCenterOfMassPosition().getX() <= constraint->getLowerLinLimit();
    }

    bool Slider_Constraint_3D_Component::has_reach_upper_limit_z()
    {
        btTransform body_transform;
        body->getMotionState()->getWorldTransform(body_transform);

        btTransform frame = constraint->getFrameOffsetA();
        btVector3 relativePosition = body_transform.getOrigin() - frame.getOrigin();

        float upper_limit = constraint->getUpperLinLimit();

        return relativePosition.z() >= upper_limit;
    }

    bool Slider_Constraint_3D_Component::has_reach_lower_limit_z()
    {
        btTransform body_transform;
        body->getMotionState()->getWorldTransform(body_transform);

        btTransform frame = constraint->getFrameOffsetA();
        btVector3 relativePosition = body_transform.getOrigin() - frame.getOrigin();

        float lower_limit = constraint->getLowerLinLimit();

        return relativePosition.z() <= lower_limit;
    }

    /*btTransform body_transform;
    body->getMotionState()->getWorldTransform(body_transform);

    btTransform frame = constraint->getFrameOffsetA();
    btVector3 relativePosition = body_transform.getOrigin() - frame.getOrigin();

    return relativePosition.z() >= constraint->getUpperLinLimit();*/
}