
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
#include "Component.hpp"
#include "Rigid_Body_3D_Component.hpp"
#include <memory>

// Forward Declarations
class btGhostObject;
struct btDefaultMotionState;
class btBoxShape;
class btSphereShape;
class btCollisionShape;
class btDiscreteDynamicsWorld;

namespace Engine
{
    using GhostObject = btGhostObject;
    using DefaultMotion = btDefaultMotionState;
    using BoxShape = btBoxShape;
    using SphereShape = btSphereShape;
    using CollisionShape = btCollisionShape;
    using DiscreteDynamicWord = btDiscreteDynamicsWorld;


    namespace Components
    {
        class Trigger_3D_Component : public Component
        {

        private:
            
            std::shared_ptr<GhostObject> ghost_object;
            std::shared_ptr<CollisionShape> shape;
            std::shared_ptr<DefaultMotion> motion_state;
            std::shared_ptr<Body_3D_Shape> body_shape;
            DiscreteDynamicWord* world;

        public:
            std::shared_ptr<SphereShape> create_sphere(std::shared_ptr<Body_3D_Shape> given_shape);
            std::shared_ptr<BoxShape> create_box(std::shared_ptr<Body_3D_Shape> given_shape);

            Trigger_3D_Component();
            ~Trigger_3D_Component();

            void set_world(DiscreteDynamicWord* given_world);
            void create_shape(std::shared_ptr<Body_3D_Shape> given_shape, Vector3f position);

            void set_owner(Entity* entity);
            Entity* get_owner();
        };

    }

}
