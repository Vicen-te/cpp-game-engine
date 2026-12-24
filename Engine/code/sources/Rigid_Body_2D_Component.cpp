
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Rigid_Body_2D_Component.hpp"
#include "../headers/Entity.hpp"
#include "../headers/Transform_Component.hpp"

#include "../headers/Circle_2D_Shape.hpp"
#include "../headers/Box_2D_Shape.hpp"
#include "../headers/Edge_2D_Shape.hpp"
#include "../headers/Polygon_2D_Shape.hpp"
#include "../headers/Chain_2D_Shape.hpp"

#include <Box2D/Box2D.h>

namespace Engine
{

	namespace Components
	{
		b2Fixture* Rigid_Body_2D_Component::create_b2circle(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def)
		{
			std::shared_ptr<Circle_2D_Shape> given_circle_shape = std::dynamic_pointer_cast<Circle_2D_Shape>(given_shape);

			b2CircleShape circle_shape;
			circle_shape.m_p.SetZero();
			circle_shape.m_radius = given_circle_shape->radius;

			shape_def.shape = &circle_shape;
			return body->get()->CreateFixture(&shape_def);
		}

		b2Fixture* Rigid_Body_2D_Component::create_b2box(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def)
		{
			std::shared_ptr<Box_2D_Shape> given_box_shape = std::dynamic_pointer_cast<Box_2D_Shape>(given_shape);

			b2PolygonShape box_shape;
			b2Vec2 given_center = b2Vec2(given_box_shape->center.x, given_box_shape->center.y);
			box_shape.SetAsBox(given_box_shape->width, given_box_shape->height, given_center, given_box_shape->angle);

			shape_def.shape = &box_shape;
			return body->get()->CreateFixture(&shape_def);
		}

		b2Fixture* Rigid_Body_2D_Component::create_b2edge(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def)
		{
			std::shared_ptr<Edge_2D_Shape> given_edge_shape = std::dynamic_pointer_cast<Edge_2D_Shape>(given_shape);

			b2EdgeShape edge_shape;
			edge_shape.m_vertex0 = b2Vec2(given_edge_shape->vertex0.x, given_edge_shape->vertex0.y);
			edge_shape.m_vertex1 = b2Vec2(given_edge_shape->vertex1.x, given_edge_shape->vertex1.y);
			edge_shape.m_vertex2 = b2Vec2(given_edge_shape->vertex2.x, given_edge_shape->vertex2.y);
			edge_shape.m_vertex3 = b2Vec2(given_edge_shape->vertex3.x, given_edge_shape->vertex3.y);
			edge_shape.m_oneSided = given_edge_shape->oneSided;

			shape_def.shape = &edge_shape;
			return body->get()->CreateFixture(&shape_def);
		}

		b2Fixture* Rigid_Body_2D_Component::create_b2polygon(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def)
		{
			std::shared_ptr<Polygon_2D_Shape> given_polygon_shape = std::dynamic_pointer_cast<Polygon_2D_Shape>(given_shape);

			int vertex_size = (int)given_polygon_shape->points.size();
			int size = vertex_size <= 8 ? vertex_size : 8;

			b2PolygonShape polygon_shape;
			b2Vec2 polygon_vertices[b2_maxPolygonVertices];

			Vector2f given_center_shape = given_polygon_shape->center;

			for (int i = 0; i < size; ++i)
			{
				polygon_vertices[i] = b2Vec2(given_polygon_shape->points[i].x + given_center_shape.x, given_polygon_shape->points[i].y + given_center_shape.y);
			}
			polygon_shape.Set(polygon_vertices, size);

			shape_def.shape = &polygon_shape;
			return body->get()->CreateFixture(&shape_def);
		}

		b2Fixture* Rigid_Body_2D_Component::create_b2chain(std::shared_ptr<Body_2D_Shape> given_shape, Shape_Def& shape_def)
		{
			std::shared_ptr<Chain_2D_Shape> given_chain_shape = std::dynamic_pointer_cast<Chain_2D_Shape>(given_shape);

			int size = (int)given_chain_shape->points.size();

			b2ChainShape chain_shape;
			std::vector<b2Vec2> chain_vertices(size); //< CreateLoop copies them

			Vector2f given_center_shape = given_chain_shape->center;

			for (int i = 0; i < size; ++i)
			{
				chain_vertices[i] = b2Vec2(given_chain_shape->points[i].x + given_center_shape.x, given_chain_shape->points[i].y + given_center_shape.y);
			}
			chain_shape.CreateLoop(chain_vertices.data(), size);

			shape_def.shape = &chain_shape;
			return body->get()->CreateFixture(&shape_def);
		}

		void Rigid_Body_2D_Component::create_b2Fixture(std::shared_ptr<Body_2D_Shape> given_shape)
		{
			Shape_Def shape_def;

			shape_def.density = given_shape->density;
			shape_def.restitution = given_shape->restitution;
			shape_def.restitutionThreshold = given_shape->restitutionThreshold;
			shape_def.friction = given_shape->friction;
			shape_def.isSensor = given_shape->trigger;
			shape_def.filter.categoryBits = given_shape->flag;
			shape_def.filter.maskBits = given_shape->colide_flag;

			Shape* shape = nullptr;

			// select
			switch (given_shape->type)
			{
				case Body_2D_Shape::Type::circle:
				{
					shape = create_b2circle(given_shape, shape_def);
					break;
				}

				case Body_2D_Shape::Type::box:
				{
					shape = create_b2box(given_shape, shape_def);
					break;
				}

				case Body_2D_Shape::Type::edge:
				{
					shape = create_b2edge(given_shape, shape_def);
					break;
				}

				case Body_2D_Shape::Type::polygon:
				{
					shape = create_b2polygon(given_shape, shape_def);
					break;
				}

				case Body_2D_Shape::Type::chain:
				{
					shape = create_b2chain(given_shape, shape_def);
					break;
				}
			}

			if (shape) set_b2Fixture(shape);
		}

		void Rigid_Body_2D_Component::set_b2Fixture(Shape* given_shape)
		{
			given_shape->SetSensor(trigger);
			shapes.push_back(given_shape);
		}

		Rigid_Body_2D_Component::Rigid_Body_2D_Component()
		{
			body = nullptr;
			trigger = false;
			center = Vector2f(0);
		}

		std::shared_ptr<Body_2D> Rigid_Body_2D_Component::get_body() const
		{
			return body;
		}

		void Rigid_Body_2D_Component::set_body(std::shared_ptr<Body_2D> given_body)
		{
			body = given_body;
		}

		void Rigid_Body_2D_Component::set_type(Type given_type)
		{
			b2BodyType type = (b2BodyType)given_type;
			body->get()->SetType(type);
		}

		void Rigid_Body_2D_Component::add_shape(std::shared_ptr<Body_2D_Shape> given_shape)
		{
			create_b2Fixture(given_shape);
		}

		//void Rigid_Body_Component::stop_using_shape()
		//{
		//	body->DestroyFixture(actual_shape);
		//}

		// radians
		std::tuple<Vector2f, float> Rigid_Body_2D_Component::get_transform()
		{
			auto& b2position = body->get()->GetPosition();
			float radians = body->get()->GetAngle();

			// float rotation = radians * (180 / std::numbers::pi); //< transform rotation z
			Vector2f position = Vector2f(b2position.x + center.x, b2position.y + center.y);
			//Vector2f position = Vector2f(b2position.x, b2position.y);

 			return std::make_tuple(position, radians);
		}

		void Rigid_Body_2D_Component::set_center(Vector2f position)
		{
			center = position;
		}

		void Rigid_Body_2D_Component::set_position(Vector2f position)
		{
			const b2Vec2 b2position = b2Vec2(position.x, position.y);
			body->get()->SetTransform(b2position, body->get()->GetAngle());
		}

		void Rigid_Body_2D_Component::set_rotation(float rotation)
		{
			// degrees to radians
			//float radians = rotation * (180 / std::numbers::pi);
			body->get()->SetTransform(body->get()->GetPosition(), rotation);
		}
		
		void Rigid_Body_2D_Component::set_transform(Vector2f position, float rotation)
		{
			const b2Vec2 b2position = b2Vec2(position.x, position.y);
			body->get()->SetTransform(b2position, rotation);
		}

		void Rigid_Body_2D_Component::add_transform(Vector2f position, float rotation)
		{
			const b2Vec2 b2actual_position = body->get()->GetPosition();
			const float b2actual_rotation = body->get()->GetAngle();

			const b2Vec2 new_position = b2Vec2(position.x + b2actual_position.x, position.y + b2actual_position.y);
			const float new_rotation = b2actual_rotation + rotation;

			body->get()->SetTransform(new_position, new_rotation);
		}

		void Rigid_Body_2D_Component::set_trigger(bool activate)
		{
			trigger = activate;

			for (auto shape : shapes)
			{
				shape->SetSensor(activate);
			}
		}

		void Rigid_Body_2D_Component::enable_continuos_collision(bool enable)
		{
			body->get()->SetBullet(enable);
		}

		void Rigid_Body_2D_Component::set_linear_velocity(Vector2f direction)
		{
			const b2Vec2 b2_velocity = b2Vec2(direction.x, direction.y);
			body->get()->SetLinearVelocity(b2_velocity);
		}

		void Rigid_Body_2D_Component::apply_force(Vector2f direction)
		{
			const b2Vec2 b2_velocity = b2Vec2(direction.x, direction.y);
			auto b2_point = body->get()->GetWorldCenter();
			body->get()->ApplyForce(b2_velocity, b2_point, true);
		}

	}
	
}
