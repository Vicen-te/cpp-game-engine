
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
#include "Component.hpp"
#include "Body_2D.hpp"
#include "Body_2D_Shape.hpp"
#include <vector>

// Forward Declarations
struct b2BodyDef;
struct b2FixtureDef;
class b2Body;
class b2Fixture;

namespace Engine
{

    namespace Components
    {
        using Body_Def = b2Body;
        using Shape = b2Fixture;
        using Shape_Def = b2FixtureDef;

        class Rigid_Body_2D_Component : public Component
        {

        public:
            enum Type
            {
                Static = 0,
                Kinematic,
                Dynamic
            };

        private:

            std::shared_ptr<Body_2D> body;
            std::vector<Shape*> shapes; // el b2World destruye la memoria del body, cuando es destruido
            
            Vector2f center;
            bool trigger;

            enum Category : uint16_t
            {
                GROUND = 0b0000000000000001,
                WORLD = 0b0000000000000010,
                ENEMY = 4,
                BULLET = 8,
            };

        private:

            b2Fixture* create_b2circle(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def);
            b2Fixture* create_b2box(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def);
            b2Fixture* create_b2edge(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def);
            b2Fixture* create_b2polygon(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def);
            b2Fixture* create_b2chain(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def);
            void create_b2Fixture(std::shared_ptr<Body_2D_Shape> given_shape);
            void set_b2Fixture(Shape* given_shape);

        public:

            Rigid_Body_2D_Component();
            ~Rigid_Body_2D_Component() = default;

            std::shared_ptr<Body_2D> get_body() const;
            void set_body(std::shared_ptr<Body_2D> given_body);
            void set_type(Type given_type);


            void add_shape(std::shared_ptr<Body_2D_Shape> given_shape);
            // void stop_using_shape();

            /// <summary>
            /// 
            /// </summary>
            /// <returns>Position, rotation</returns>
            std::tuple< Vector2f, float> get_transform();

            // to draw render
            void set_center(Vector2f position);
            void set_position(Vector2f position);
            void set_rotation(float rotation);

            void set_transform(Vector2f position, float rotation);
            void add_transform(Vector2f position, float rotation);

            void set_trigger(bool trigger);
            void enable_continuos_collision(bool enable);

            // Add force, torque, impulse, angular vel, masa, isAwake, getUserData, set_enable.
            void set_linear_velocity(Vector2f velocity);
            //void set_angular_velocity();

            void apply_force(Vector2f direction);
            //void apply_force_to_center();
            //void apply_torque();
            //void apply_linear_impulse();
            //void apply_linear_impulse_to_center();
            //void apply_angular_impulse();

            //float get_mass();
            //void setMasssdata(); //< TODO

            //void get_world_point();
            //void get_local_point();

            //void get_world_vector();
            //void get_local_vector();

            //void get_linear_velocity_from_world_point();
            //void get_linear_velocity_from_world_point();
        };
    
        using Rigid_Body_Type = Rigid_Body_2D_Component::Type;
    }
   
}
