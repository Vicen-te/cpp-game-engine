
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
#include "Component.hpp"
#include "Rigid_Body_3D_Component.hpp"
#include "Box_3D_Shape.hpp"
#include <memory>

// Forward Declarations
class btRigidBody;
class btHingeConstraint;
class btDiscreteDynamicsWorld;
struct btVehicleRaycaster;
class btRaycastVehicle;

namespace Engine
{
    using Rigidbody = btRigidBody;
    using DiscreteDynamicWord = btDiscreteDynamicsWorld;

    using VehicleRaycaster = btVehicleRaycaster;
    using RaycastVehicle = btRaycastVehicle;

    namespace Components
    {
        class Vehicle_3D_Component : public Component
        {

        private:
            
            // vehicle
            std::shared_ptr<Box_3D_Shape> shape;

            std::shared_ptr<VehicleRaycaster> vehicle_raycaster;
            std::shared_ptr<RaycastVehicle> vehicle;
            DiscreteDynamicWord* world;
            void* tuning;

            // wheels
            float wheel_radius;
            float wheel_suspension;

            Vector3f wheel_direction; // La dirección de la suspensión
            Vector3f wheel_axle; // El eje de la rueda

            // game
            float force;
            float brake;

        public:
            Vehicle_3D_Component();
            ~Vehicle_3D_Component();

            void set_world(DiscreteDynamicWord* given_world);
            void create_vehicle(std::shared_ptr<Rigid_Body_3D_Component> rigid_body);

            void set_wheel_configuration
            (
                float radius,
                float suspension,
                Vector3f suspension_direction,
                Vector3f wheel_axle
            );

            void set_created_wheels_configuration();

            void add_wheel (Vector3f given_connection_point, bool isFrontWheel = false );
            inline void add_shape(std::shared_ptr<Box_3D_Shape> given_shape) { shape = given_shape; }
            
            void active_engine();
            void stop_engine();

            void set_steer_angle_wheels(float wheel_1, float wheel_2, float wheel_3, float wheel_4);
            void set_steer_angle_wheels(float steer_angle);

            void set_engine_force(float given_speed);
            void set_engine_brake(float given_brake);
            void update(float delta_time);
        };
    }

}
