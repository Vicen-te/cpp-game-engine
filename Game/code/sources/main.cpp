
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include <memory>
#include <functional>

#include <maths.hpp>
#include <Window.hpp>
#include <Scene.hpp>

#include <Light_Component.hpp>
#include <Transform_Component.hpp>
#include <Model_Component.hpp>
#include <Camera_Component.hpp>
#include <Sound_Component.hpp>
#include <Music_Component.hpp>
#include <Cube_Collider.hpp>

#include <Circle_2D_Shape.hpp>
#include <Box_2D_Shape.hpp>
#include <Edge_2D_Shape.hpp>
#include <Polygon_2D_Shape.hpp>
#include <Chain_2D_Shape.hpp>

#include "../headers/Number_Controller.hpp"
#include "../headers/Player_Controller.hpp"
#include "../headers/Finish_Controller.hpp"
#include "../headers/Robot_Controller.hpp"
#include "../headers/Intelligent_Robot.hpp"
#include "../headers/Camera_Controller.hpp"

#include "../headers/Camera_Controller2D.hpp"
#include "../headers/CameraArm_Controller.hpp"
#include "../headers/Game_Input_Handler.hpp"
#include "../headers/Car_Controller.hpp"
#include "../headers/Dispenser.hpp"
#include "../headers/Lift_Collider_Controller.hpp"
#include "../headers/Limits_2D.hpp"
#include "../headers/Finish_2D_Scene.hpp"

#include "../headers/Tank_Controller.hpp"
#include "../headers/Cannon_Controller.hpp"
#include "../headers/Plataform_Controller.hpp"
#include "../headers/Key_Controller.hpp"
#include "../headers/Finish_3D_Scene.hpp"

using namespace Game;

//static void configure1_0(Scene& scene)
//{
//    // ---------------------- Audio  ----------------------
//
//    std::shared_ptr<Entity> audio = std::make_shared<Entity>("audio");
//    std::shared_ptr<Music_Component> music_component = std::make_shared<Music_Component>("../../audio/rainforest-ambience.ogg");
//    scene.add_component<Music_Component>(music_component);
//    audio->add_component("transform", music_component);
//    //music_component->play(-1, 4000);
//
//    std::shared_ptr<Sound_Component> sound_component = std::make_shared<Sound_Component>("../../audio/throw-knife.wav");
//    scene.add_component<Sound_Component>(sound_component);
//    audio->add_component("transform", sound_component);
//    //sound_component->play(-1, 0);
//
//    // ---------------------- Sphere ----------------------
//
//    std::shared_ptr<Entity> sphere1 = std::make_shared<Entity>("sphere1");
//    std::shared_ptr<Transform_Component> sphere_transform = std::make_shared<Transform_Component>();
//    sphere_transform->position = Vector3f(0.f, 0.f, 0.f);
//    sphere_transform->scale = Vector3f(0.05f, 0.05f, 0.05f);
//    sphere1->add_component("transform", sphere_transform);
//
//    std::shared_ptr<Model_Component> sphere_model = std::make_shared<Model_Component>("../../../assets/utah-teapot.obj");
//    scene.add_component<Model_Component>(sphere_model);
//    sphere1->add_component("model", sphere_model);
//
//    // controller
//    std::shared_ptr<Number_Controller> sphere_controller = std::make_shared<Number_Controller>();
//    scene.add_component<Number_Controller>(sphere_controller);
//    sphere1->add_component("controller", sphere_controller);
//
//
//    // ---------------------- Sphere 2 ----------------------
//
//    std::shared_ptr<Entity> sphere2 = std::make_shared<Entity>("sphere2");
//    std::shared_ptr<Transform_Component> sphere_transform2 = std::make_shared<Transform_Component>();
//    sphere_transform2->position = Vector3f(2.5f, 0.f, 0.f);
//    sphere2->add_component("transform", sphere_transform2);
//
//    std::shared_ptr<Model_Component> sphere_model2 = std::make_shared<Model_Component>("../../../assets/sphere.obj");
//    scene.add_component<Model_Component>(sphere_model2);
//    sphere1->add_component("model", sphere_model2);
//
//
//    // ---------------------- Sphere 3 ----------------------
//
//    std::shared_ptr<Entity> sphere3 = std::make_shared<Entity>("sphere3");
//    std::shared_ptr<Transform_Component> sphere_transform3 = std::make_shared<Transform_Component>();
//    sphere_transform3->position = Vector3f(-2.5f, 0.3f, 0.f);
//    sphere3->add_component("transform", sphere_transform3);
//
//
//    std::shared_ptr<Model_Component> sphere_model3 = std::make_shared<Model_Component>("../../../assets/stanford-bunny.obj");
//    scene.add_component<Model_Component>(sphere_model3);
//    sphere1->add_component("model", sphere_model3);
//
//
//    // ---------------------- Floor ----------------------
//
//    std::shared_ptr<Entity> floor = std::make_shared<Entity>("floor");
//    std::shared_ptr<Transform_Component> floor_transform = std::make_shared<Transform_Component>();
//    floor_transform->position = Vector3f(0.f, -0.65f, 0.f);
//    floor_transform->scale = Vector3f(2.1f, 1.f, 2.0f);
//    floor->add_component("transform", floor_transform);
//
//    std::shared_ptr<Model_Component> floor_model = std::make_shared<Model_Component>("../../../assets/floor.obj");
//    scene.add_component<Model_Component>(floor_model);
//    sphere1->add_component("model", floor_model);
//
//
//    // ---------------------- Hide Entity ----------------------
//
//    Hide_Shared_Entity hide_shared_entity = [&](std::shared_ptr<Entity> entity) { scene.hide_entity(entity); };
//    Hide_Entity hide_entity = [&](Entity* entity) { scene.hide_entity(entity); };
//
//
//    // ---------------------- Wall 1 ----------------------
//
//    std::shared_ptr<Entity> wall1 = std::make_shared<Entity>("wall1");
//    std::shared_ptr<Transform_Component> wall_transform1 = std::make_shared<Transform_Component>();
//    wall_transform1->position = Vector3f(12.5f, 5.5f, 0.f);
//    wall_transform1->set_rotation_degrees(Vector3f(0.f, 0.f, 90.0f));
//    wall_transform1->scale = Vector3f(1.f, 1.f, 2.f);
//    wall1->add_component("transform", wall_transform1);
//
//
//    std::shared_ptr<Model_Component> wall_model1 = std::make_shared<Model_Component>("../../../assets/floor.obj");
//    scene.add_component<Model_Component>(wall_model1);
//    sphere1->add_component("model", wall_model1);
//
//
//    // ---------------------- Wall 2 ----------------------
//
//    std::shared_ptr<Entity> wall2 = scene.create_entity("Wall2");
//    std::shared_ptr<Transform_Component> wall_transform2 = scene.create_component<Transform_Component>();
//    wall_transform2->position = glt::Vector3(-12.5f, 5.5f, 0.f);
//    wall_transform2->set_rotation_degrees(glt::Vector3(0.f, 0.f, 90.0f));
//    wall_transform2->scale = glt::Vector3(1.f, 1.f, 2.f);
//    wall2->add_component("transform", wall_transform2);
//
//    std::shared_ptr<Model_Component> wall_model2 = scene.create_component<Model_Component>("../../../assets/floor.obj");
//    wall2->add_component("model", wall_model2);
//
//
//    // ---------------------- Wall 3 ----------------------
//
//    std::shared_ptr<Entity> wall3 = scene.create_entity("Wall3");
//    std::shared_ptr<Transform_Component> wall_transform3 = scene.create_component<Transform_Component>();
//    wall_transform3->position = glt::Vector3(0.f, 5.5f, -12.5f);
//    wall_transform3->set_rotation_degrees(glt::Vector3(90.f, 0.f, 90.0f));
//    wall_transform3->scale = glt::Vector3(1.f, 1.f, 2.f);
//    wall3->add_component("transform", wall_transform3);
//
//    std::shared_ptr<Model_Component> wall_model3 = scene.create_component<Model_Component>("../../../assets/floor.obj");
//    wall3->add_component("model", wall_model3);
//
//
//    // ---------------------- Wall 4 ----------------------
//
//    std::shared_ptr<Entity> wall4 = scene.create_entity("Wall4");
//    std::shared_ptr<Transform_Component> wall_transform4 = scene.create_component<Transform_Component>();
//    wall_transform4->position = glt::Vector3(0.f, 5.5f, 12.5f);
//    wall_transform4->set_rotation_degrees(glt::Vector3(90.f, 0.f, 90.0f));
//    wall_transform4->scale = glt::Vector3(1.f, 1.f, 2.f);
//    wall4->add_component("transform", wall_transform4);
//
//    std::shared_ptr<Model_Component> wall_model4 = scene.create_component<Model_Component>("../../../assets/floor.obj");
//    wall4->add_component("model", wall_model4);
//
//
//    // ---------------------- Number 1 ----------------------
//
//    std::shared_ptr<Entity> n1 = scene.create_entity("Number1");
//    std::shared_ptr<Transform_Component> n_transform1 = scene.create_component<Transform_Component>();
//    n_transform1->position = glt::Vector3(5.f, 1.25f, 4.f);
//    n_transform1->scale = glt::Vector3(5.f, 5.f, 5.f);
//    n1->add_component("transform", n_transform1);
//
//    std::shared_ptr<Model_Component> n_model1 = scene.create_component<Model_Component>("../../../assets/Numbers2/001.obj");
//    n1->add_component("model", n_model1);
//
//    // controller
//    std::shared_ptr<Number_Controller> n_controller_1 = scene.create_controller<Number_Controller>();
//    n1->add_component("controller", n_controller_1);
//
//
//    // ---------------------- Number 2 ----------------------
//
//    std::shared_ptr<Entity> n2 = scene.create_entity("Number2");
//    std::shared_ptr<Transform_Component> n_transform2 = scene.create_component<Transform_Component>();
//    n_transform2->position = glt::Vector3(0.f, 1.25f, 6.f);
//    n_transform2->scale = glt::Vector3(5.f, 5.f, 5.f);
//    n2->add_component("transform", n_transform2);
//
//    std::shared_ptr<Model_Component> n_model2 = scene.create_component<Model_Component>("../../../assets/Numbers2/002.obj");
//    n2->add_component("model", n_model2);
//
//    // controller
//    std::shared_ptr<Number_Controller> n_controller_2 = scene.create_controller<Number_Controller>();
//    n2->add_component("controller", n_controller_2);
//
//
//    // ---------------------- Number 3 ----------------------
//
//    std::shared_ptr<Entity> n3 = scene.create_entity("Number3");
//    std::shared_ptr<Transform_Component> n_transform3 = scene.create_component<Transform_Component>();
//    n_transform3->position = glt::Vector3(-5.f, 1.25f, 4.f);
//    n_transform3->scale = glt::Vector3(5.f, 5.f, 5.f);
//    n3->add_component("transform", n_transform3);
//
//    std::shared_ptr<Model_Component> n_model3 = scene.create_component<Model_Component>("../../../assets/Numbers2/003.obj");
//    n3->add_component("model", n_model3);
//
//    // controller
//    std::shared_ptr<Number_Controller> n_controller_3 = scene.create_controller<Number_Controller>();
//    n3->add_component("controller", n_controller_3);
//
//
//    // ---------------------- Number 4 ----------------------
//
//    std::shared_ptr<Entity> n4 = scene.create_entity("Number4");
//    std::shared_ptr<Transform_Component> n_transform4 = scene.create_component<Transform_Component>();
//    n_transform4->position = glt::Vector3(4.f, 1.25f, -5.f);
//    n_transform4->scale = glt::Vector3(5.f, 5.f, 5.f);
//    n4->add_component("transform", n_transform4);
//
//    std::shared_ptr<Model_Component> n_model4 = scene.create_component<Model_Component>("../../../assets/Numbers2/004.obj");
//    n4->add_component("model", n_model4);
//
//    // controller
//    std::shared_ptr<Number_Controller> n_controller_4 = scene.create_controller<Number_Controller>();
//    n4->add_component("controller", n_controller_4);
//
//
//    // ---------------------- Number 5 ----------------------
//
//    std::shared_ptr<Entity> n5 = scene.create_entity("Number5");
//    std::shared_ptr<Transform_Component> n_transform5 = scene.create_component<Transform_Component>();
//    n_transform5->position = glt::Vector3(-4.f, 1.25f, -5.f);
//    n_transform5->scale = glt::Vector3(5.f, 5.f, 5.f);
//    n5->add_component("transform", n_transform5);
//
//    std::shared_ptr<Model_Component> n_model5 = scene.create_component<Model_Component>("../../../assets/Numbers2/005.obj");
//    n5->add_component("model", n_model5);
//
//    // controller
//    std::shared_ptr<Number_Controller> n_controller_5 = scene.create_controller<Number_Controller>();
//    n5->add_component("controller", n_controller_5);
//
//
//    // ---------------------- N Vector ----------------------
//
//    std::vector< std::shared_ptr<Entity> > numbers;
//    numbers.push_back(n1);
//    numbers.push_back(n2);
//    numbers.push_back(n3);
//    numbers.push_back(n4);
//    numbers.push_back(n5);
//
//
//    // ---------------------- N Walls ----------------------
//
//    std::vector< std::shared_ptr<Entity> > walls;
//    walls.push_back(wall1);
//    walls.push_back(wall2);
//    walls.push_back(wall3);
//    walls.push_back(wall4);
//
//
//    // ---------------------- Camera ----------------------
//
//    Entity camera;
//    std::shared_ptr<Camera_Component>camera_component = scene.create_component<Camera_Component>();
//    camera_component->set_fov(20.f);
//    camera_component->set_near(1.f);
//    camera_component->set_far(50.f);
//    camera_component->set_aspect_ratio(1.f);
//    camera.add_component("camera", camera_component);
//
//    std::shared_ptr<Transform_Component> camera_transform = scene.create_component<Transform_Component>();
//    camera.add_component("transform", camera_transform);
//
//    std::shared_ptr<Transform_Component> camera_transform_component = camera.get_component<Transform_Component>();
//    camera_transform_component->position = glt::Vector3(0.f, 0.f, -5.f);
//    camera_transform_component->set_rotation_degrees(glt::Vector3(0.f, 0.f, 0.0f));
//
//
//    // ------------ Camera Fly - Previsulize Scene ------------
//
//    //std::shared_ptr<Camera_Controller> camera_controller = scene.create_controller<Camera_Controller>();
//    //camera.add_component("controller", camera_controller);
//    //scene.get_message_dispatcher().add(*camera_controller);
//    //camera_controller->Start();
//
//
//    // ---------------------- Camera Arm ----------------------
//    std::shared_ptr<CameraArm_Controller> camera_controller = scene.create_controller<CameraArm_Controller>();
//    camera_controller->set_arm_length(15.f);
//    camera.add_component("controller", camera_controller);
//    scene.get_message_dispatcher().add(*camera_controller);
//
//
//    // ---------------------- Player ----------------------
//
//    Entity player;
//    std::shared_ptr<Transform_Component>player_transform = scene.create_component<Transform_Component>();
//    player_transform->position = glt::Vector3(0.f, 0.5f, 4.f);
//    player_transform->scale = glt::Vector3(.5f, .4f, .5f);
//    player.add_component("transform", player_transform);
//
//    std::shared_ptr<Model_Component>player_component = scene.create_component<Model_Component>("../../../assets/Bean/bean.obj");
//    player.add_component("model", player_component);
//
//    // player controller
//    std::shared_ptr<Player_Controller> player_controller = scene.create_controller<Player_Controller>();
//    player_controller->set_camera_arm(&*camera_controller);
//    player.add_component("player_controller", player_controller);
//    scene.get_message_dispatcher().add(*player_controller);
//
//    // finish controller
//    std::shared_ptr<Finish_Controller> finish_controller = scene.create_controller<Finish_Controller>();
//    finish_controller->start(walls, hide_entity, hide_shared_entity);
//    player.add_component("finish_controller", finish_controller);
//
//
//    // ---------------------- Player Collider ----------------------
//
//    std::shared_ptr<Cube_Collider> player_collider = scene.create_collider<Cube_Collider>();
//    player_collider->set_dimension(glm::vec3(1, 1, 1));
//    player.add_component("collider", player_collider);
//
//
//    // ---------------------- Number1 Collider ----------------------
//
//    std::shared_ptr<Cube_Collider> n1_collider_component = scene.create_collider<Cube_Collider>();
//    n1_collider_component->set_dimension(glm::vec3(1, 1, 1));
//    n1_collider_component->trigger = true;
//    n1->add_component("collider", n1_collider_component);
//
//
//    // ---------------------- Number2 Collider ----------------------
//
//    std::shared_ptr<Cube_Collider> n2_collider_component = scene.create_collider<Cube_Collider>();
//    n2_collider_component->set_dimension(glm::vec3(1, 1, 1));
//    n2_collider_component->trigger = true;
//    n2->add_component("collider", n2_collider_component);
//
//
//    // ---------------------- Number3 Collider ----------------------
//
//    std::shared_ptr<Cube_Collider> n3_collider_component = scene.create_collider<Cube_Collider>();
//    n3_collider_component->set_dimension(glm::vec3(1, 1, 1));
//    n3_collider_component->trigger = true;
//    n3->add_component("collider", n3_collider_component);
//
//
//    // ---------------------- Number4 Collider ----------------------
//
//    std::shared_ptr<Cube_Collider> n4_collider_component = scene.create_collider<Cube_Collider>();
//    n4_collider_component->set_dimension(glm::vec3(1, 1, 1));
//    n4_collider_component->trigger = true;
//    n4->add_component("collider", n4_collider_component);
//
//
//    // ---------------------- Number5 Collider ----------------------
//
//    std::shared_ptr<Cube_Collider> n5_collider_component = scene.create_collider<Cube_Collider>();
//    n5_collider_component->set_dimension(glm::vec3(1, 1, 1));
//    n5_collider_component->trigger = true;
//    n5->add_component("collider", n5_collider_component);
//
//
//    // ---------------------- Wall Collider1 ----------------------
//
//    std::shared_ptr<Cube_Collider> wall_collider_component1 = scene.create_collider<Cube_Collider>();
//    wall_collider_component1->set_dimension(glm::vec3(0.45f, 1, 25.5f));
//    wall_collider_component1->static_object = true;
//    wall1->add_component("collider", wall_collider_component1);
//
//
//    // ---------------------- Wall Collider2 ----------------------
//
//    std::shared_ptr<Cube_Collider> wall_collider_component2 = scene.create_collider<Cube_Collider>();
//    wall_collider_component2->set_dimension(glm::vec3(0.45f, 1, 25.5f));
//    wall_collider_component2->static_object = true;
//    wall2->add_component("collider", wall_collider_component2);
//
//
//    // ---------------------- Wall Collider3 ----------------------
//
//    std::shared_ptr<Cube_Collider> wall_collider_component3 = scene.create_collider<Cube_Collider>();
//    wall_collider_component3->set_dimension(glm::vec3(25.5f, 1, 0.45f));
//    wall_collider_component3->static_object = true;
//    wall3->add_component("collider", wall_collider_component3);
//
//
//    // ---------------------- Wall Collider4 ----------------------
//
//    std::shared_ptr<Cube_Collider> wall_collider_component4 = scene.create_collider<Cube_Collider>();
//    wall_collider_component4->set_dimension(glm::vec3(25.5f, 1, 0.45f));
//    wall_collider_component4->static_object = true;
//    wall4->add_component("collider", wall_collider_component4);
//
//
//    // ---------------------- Camera Parent ----------------------
//
//    camera.set_parent(player);
//
//
//    // ---------------------- Robot ----------------------
//
//    std::shared_ptr<Entity> robot = scene.create_entity("Robot");
//    std::shared_ptr<Transform_Component>robot_transform = scene.create_component<Transform_Component>();
//    robot_transform->position = glt::Vector3(4.f, 0.f, 0.f);
//    robot_transform->scale = glt::Vector3(.4f, .4f, .4f);
//    robot->add_component("transform", robot_transform);
//
//    std::shared_ptr<Model_Component>robot_component = scene.create_component<Model_Component>("../../../assets/eva/Eva.obj");
//    robot->add_component("model", robot_component);
//
//    // controller - dumb robot or intelligent robot.
//    //std::shared_ptr<Intelligent_Robot> robot_controller = scene.create_controller<Intelligent_Robot>();
//    //robot->add_component("controller", robot_controller);
//    //robot_controller->start(numbers);
//
//    std::shared_ptr<Robot_Controller> robot_controller = scene.create_controller<Robot_Controller>();
//    robot->add_component("controller", robot_controller);
//    robot_controller->start(sound_component);
//
//    // finish controller
//    std::shared_ptr<Finish_Controller> finish_controller2 = scene.create_controller<Finish_Controller>();
//    finish_controller2->start(walls, hide_entity, hide_shared_entity);
//    robot->add_component("finish_controller", finish_controller2);
//
//
//    // ---------------------- Robot Collider ----------------------
//
//    std::shared_ptr<Cube_Collider> robot_collider = scene.create_collider<Cube_Collider>();
//    robot_collider->set_dimension(glm::vec3(1, 1, 1));
//    robot->add_component("collider", robot_collider);
//
//
//    // ---------------------- Game Input ----------------------
//
//    std::shared_ptr<Game_Input_Handler> game_input = std::make_shared< Game_Input_Handler >();
//    scene.get_message_dispatcher().add(*game_input);
//    game_input->set_scene(&scene);
//
//
//    // ---------------------- Light ----------------------
//
//    Entity light;
//    std::shared_ptr<Transform_Component>light_transform = scene.create_component<Transform_Component>();
//    light_transform->position = glt::Vector3(10.f, 10.f, 10.f);
//    light.add_component("transform", light_transform);
//
//    std::shared_ptr<Light_Component>light_component = scene.create_component<Light_Component>();
//    light.add_component("light", light_component);
//}

static void configure1_1(Scene& scene)
{
    // ---------------------- Audio  ----------------------     

    std::shared_ptr<Entity> audio = std::make_shared<Entity>("audio");

    std::shared_ptr<Music_Component> music_component = audio->add_component<Music_Component>("music", "../../../audio/1/rainforest-ambience.ogg");
    std::shared_ptr<Sound_Component> sound_component = audio->add_component<Sound_Component>("sound", "../../../audio/1/throw-knife.wav");

    scene.add_entity(audio);


    // ---------------------- Sphere ----------------------

    std::shared_ptr<Entity> sphere1 = std::make_shared<Entity>("sphere");
    std::shared_ptr<Transform_Component> sphere_transform1 = sphere1->add_component<Transform_Component>("transform");
    sphere_transform1->position = Vector3f(0.f, 0.f, 0.f);
    sphere_transform1->scale = Vector3f(0.05f, 0.05f, 0.05f);

    std::shared_ptr<Model_Component> sphere_model1 = sphere1->add_component<Model_Component>("model", "../../../assets/1/standar/utah-teapot.obj");

    // controller
    std::shared_ptr<Number_Controller> sphere_controller1 = sphere1->add_component<Number_Controller>("controller");

    scene.add_entity(sphere1);


    // ---------------------- Sphere 2 ----------------------

    std::shared_ptr<Entity> sphere2 = std::make_shared<Entity>("sphere2");
    std::shared_ptr<Transform_Component> sphere_transform2 = sphere2->add_component<Transform_Component>("transform");
    sphere_transform2->position = Vector3f(2.5f, 0.f, 0.f);

    std::shared_ptr<Model_Component> sphere_model2 = sphere2->add_component<Model_Component>("model", "../../../assets/1/standar/sphere.obj");

    scene.add_entity(sphere2);


    // ---------------------- Sphere 3 ----------------------

    std::shared_ptr<Entity> sphere3 = std::make_shared<Entity>("sphere3");
    std::shared_ptr<Transform_Component> sphere_transform3 = sphere3->add_component<Transform_Component>("transform");
    sphere_transform3->position = Vector3f(-2.5f, 0.3f, 0.f);

    std::shared_ptr<Model_Component> sphere_model3 = sphere3->add_component<Model_Component>("model", "../../../assets/1/standar/stanford-bunny.obj");

    scene.add_entity(sphere3);


    // ---------------------- Floor ----------------------

    std::shared_ptr<Entity> floor = std::make_shared<Entity>("floor");
    std::shared_ptr<Transform_Component> floor_transform = floor->add_component<Transform_Component>("transform");
    floor_transform->position = Vector3f(0.f, -0.65f, 0.f);
    floor_transform->scale = Vector3f(2.1f, 1.f, 2.0f);

    std::shared_ptr<Model_Component> floor_model = floor->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    scene.add_entity(floor);


    // ---------------------- Hide Entity ----------------------

    Hide_Shared_Entity hide_shared_entity = [&](std::shared_ptr<Entity> entity) { scene.hide_entity(entity); };
    Hide_Entity hide_entity = [&](Entity* entity) { scene.hide_entity(entity); };


    // ---------------------- Wall 1 ----------------------

    std::shared_ptr<Entity> wall1 = std::make_shared<Entity>("Wall1");
    std::shared_ptr<Transform_Component> wall_transform1 = wall1->add_component<Transform_Component>("transform");
    wall_transform1->position = Vector3f(12.5f, 5.5f, 0.f);
    wall_transform1->set_rotation_degrees(Vector3f(0.f, 0.f, 90.0f));
    wall_transform1->scale = Vector3f(1.f, 1.f, 2.f);

    std::shared_ptr<Model_Component> wall_model1 = wall1->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    scene.add_entity(wall1);


    // ---------------------- Wall 2 ----------------------

    std::shared_ptr<Entity> wall2 = std::make_shared<Entity>("Wall2");
    std::shared_ptr<Transform_Component> wall_transform2 = wall2->add_component<Transform_Component>("transform");
    wall_transform2->position = Vector3f(-12.5f, 5.5f, 0.f);
    wall_transform2->set_rotation_degrees(Vector3f(0.f, 0.f, 90.0f));
    wall_transform2->scale = Vector3f(1.f, 1.f, 2.f);

    std::shared_ptr<Model_Component> wall_model2 = wall2->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    scene.add_entity(wall2);


    // ---------------------- Wall 3 ----------------------

    std::shared_ptr<Entity> wall3 = std::make_shared<Entity>("Wall3");
    std::shared_ptr<Transform_Component> wall_transform3 = wall3->add_component<Transform_Component>("transform");
    wall_transform3->position = Vector3f(0.f, 5.5f, -12.5f);
    wall_transform3->set_rotation_degrees(Vector3f(90.f, 0.f, 90.0f));
    wall_transform3->scale = Vector3f(1.f, 1.f, 2.f);

    std::shared_ptr<Model_Component> wall_model3 = wall3->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    scene.add_entity(wall3);


    // ---------------------- Wall 4 ----------------------

    std::shared_ptr<Entity> wall4 = std::make_shared<Entity>("Wall4");
    std::shared_ptr<Transform_Component> wall_transform4 = wall4->add_component<Transform_Component>("transform");
    wall_transform4->position = Vector3f(0.f, 5.5f, 12.5f);
    wall_transform4->set_rotation_degrees(Vector3f(90.f, 0.f, 90.0f));
    wall_transform4->scale = Vector3f(1.f, 1.f, 2.f);

    std::shared_ptr<Model_Component> wall_model4 = wall4->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    scene.add_entity(wall4);


    // ---------------------- Number 1 ----------------------

    std::shared_ptr<Entity> n1 = std::make_shared<Entity>("Number1");
    std::shared_ptr<Transform_Component> n_transform1 = n1->add_component<Transform_Component>("transform");
    n_transform1->position = Vector3f(5.f, 1.25f, 4.f);
    n_transform1->scale = Vector3f(5.f, 5.f, 5.f);

    std::shared_ptr<Model_Component> n_model1 = n1->add_component<Model_Component>("model", "../../../assets/1/number/001.obj");

    // controller
    std::shared_ptr<Number_Controller> n_controller_1 = n1->add_component<Number_Controller>("controller");

    scene.add_entity(n1);


    // ---------------------- Number 2 ----------------------

    std::shared_ptr<Entity> n2 = std::make_shared<Entity>("Number2");
    std::shared_ptr<Transform_Component> n_transform2 = n2->add_component<Transform_Component>("transform");
    n_transform2->position = Vector3f(0.f, 1.25f, 6.f);
    n_transform2->scale = Vector3f(5.f, 5.f, 5.f);

    std::shared_ptr<Model_Component> n_model2 = n2->add_component<Model_Component>("model", "../../../assets/1/number/002.obj");

    // controller
    std::shared_ptr<Number_Controller> n_controller_2 = n2->add_component<Number_Controller>("controller");

    scene.add_entity(n2);


    // ---------------------- Number 3 ----------------------

    std::shared_ptr<Entity> n3 = std::make_shared<Entity>("Number3");
    std::shared_ptr<Transform_Component> n_transform3 = n3->add_component<Transform_Component>("transform");
    n_transform3->position = Vector3f(-5.f, 1.25f, 4.f);
    n_transform3->scale = Vector3f(5.f, 5.f, 5.f);

    std::shared_ptr<Model_Component> n_model3 = n3->add_component<Model_Component>("model", "../../../assets/1/number/003.obj");

    // controller
    std::shared_ptr<Number_Controller> n_controller_3 = n3->add_component<Number_Controller>("controller");

    scene.add_entity(n3);


    // ---------------------- Number 4 ----------------------

    std::shared_ptr<Entity> n4 = std::make_shared<Entity>("Number4");
    std::shared_ptr<Transform_Component> n_transform4 = n4->add_component<Transform_Component>("transform");
    n_transform4->position = Vector3f(4.f, 1.25f, -5.f);
    n_transform4->scale = Vector3f(5.f, 5.f, 5.f);

    std::shared_ptr<Model_Component> n_model4 = n4->add_component<Model_Component>("model", "../../../assets/1/number/004.obj");

    // controller
    std::shared_ptr<Number_Controller> n_controller_4 = n4->add_component<Number_Controller>("controller");
    
    scene.add_entity(n4);


    // ---------------------- Number 5 ----------------------

    std::shared_ptr<Entity> n5 = std::make_shared<Entity>("Number5");
    std::shared_ptr<Transform_Component> n_transform5 = n5->add_component<Transform_Component>("transform");
    n_transform5->position = Vector3f(-4.f, 1.25f, -5.f);
    n_transform5->scale = Vector3f(5.f, 5.f, 5.f);

    std::shared_ptr<Model_Component> n_model5 = n5->add_component<Model_Component>("model", "../../../assets/1/number/005.obj");

    // controller
    std::shared_ptr<Number_Controller> n_controller_5 = n5->add_component<Number_Controller>("controller");

    scene.add_entity(n5);


    // ---------------------- N Vector ----------------------

    std::vector< std::shared_ptr<Entity> > numbers;
    numbers.push_back(n1);
    numbers.push_back(n2);
    numbers.push_back(n3);
    numbers.push_back(n4);
    numbers.push_back(n5);


    // ---------------------- N Walls ----------------------

    std::vector< std::shared_ptr<Entity> > walls;
    walls.push_back(wall1);
    walls.push_back(wall2);
    walls.push_back(wall3);
    walls.push_back(wall4);


    // ---------------------- Camera ----------------------

    std::shared_ptr<Entity> camera = std::make_shared<Entity>("camera");

    std::shared_ptr<Camera_Component>camera_component = camera->add_component<Camera_Component>("camera");
    std::shared_ptr<Transform_Component> camera_transform = camera->add_component<Transform_Component>("transform");

    camera_component->set_fov(20.f);
    camera_component->set_near(1.f);
    camera_component->set_far(70.f);
    camera_component->set_aspect_ratio(1.f);

    std::shared_ptr<Transform_Component> camera_transform_component = camera->get_component<Transform_Component>();
    camera_transform_component->position = Vector3f(0.f, 5.f, -5.f);
    camera_transform_component->set_rotation_degrees(Vector3f(25.f, -90.f, 0.0f)); // initial arm angles (pitch, azimuth)

    scene.add_entity(camera);


    // ------------ Camera Fly - Previsulize Scene ------------

    //std::shared_ptr<Camera_Controller> camera_controller = camera->add_component<Camera_Controller>("controller");

    //scene.get_message_dispatcher().add(*camera_controller);
    //camera_controller->Start();

    //scene.add_entity_component(camera_controller);

    // ---------------------- Camera Arm ----------------------

    std::shared_ptr<CameraArm_Controller> camera_controller = camera->add_component<CameraArm_Controller>("controller");

    camera_controller->set_arm_length(20.f);
    scene.get_message_dispatcher().add(*camera_controller);


    // ---------------------- Player ----------------------

    std::shared_ptr<Entity> player = std::make_shared<Entity>("player");
    std::shared_ptr<Transform_Component>player_transform = player->add_component<Transform_Component>("transform");
    player_transform->position = Vector3f(0.f, 0.5f, 4.f);
    player_transform->scale = Vector3f(.5f, .4f, .5f);

    std::shared_ptr<Model_Component>player_component = player->add_component<Model_Component>("model", "../../../assets/1/player/bean.obj");


    // player controller
    std::shared_ptr<Player_Controller> player_controller = player->add_component<Player_Controller>("player_controller");

    player_controller->set_camera_arm(&*camera_controller);
    scene.get_message_dispatcher().add(*player_controller);


    // finish controller
    std::shared_ptr<Finish_Controller> finish_controller1 = player->add_component<Finish_Controller>("finish_controller");

    finish_controller1->start(walls, hide_entity, hide_shared_entity);

    scene.add_entity(player);


    // ---------------------- Player Collider ----------------------

    std::shared_ptr<Cube_Collider> player_collider = player->add_component<Cube_Collider>("collider");

    player_collider->set_dimension(glm::vec3(1, 1, 1));


    // ---------------------- Number1 Collider ----------------------

    std::shared_ptr<Cube_Collider> n1_collider_component = n1->add_component<Cube_Collider>("collider");

    n1_collider_component->set_dimension(glm::vec3(1, 1, 1));
    n1_collider_component->trigger = true;


    // ---------------------- Number2 Collider ----------------------

    std::shared_ptr<Cube_Collider> n2_collider_component = n2->add_component<Cube_Collider>("collider");

    n2_collider_component->set_dimension(glm::vec3(1, 1, 1));
    n2_collider_component->trigger = true;


    // ---------------------- Number3 Collider ----------------------

    std::shared_ptr<Cube_Collider> n3_collider_component = n3->add_component<Cube_Collider>("collider");

    n3_collider_component->set_dimension(glm::vec3(1, 1, 1));
    n3_collider_component->trigger = true;


    // ---------------------- Number4 Collider ----------------------

    std::shared_ptr<Cube_Collider> n4_collider_component = n4->add_component<Cube_Collider>("collider");

    n4_collider_component->set_dimension(glm::vec3(1, 1, 1));
    n4_collider_component->trigger = true;


    // ---------------------- Number5 Collider ----------------------

    std::shared_ptr<Cube_Collider> n5_collider_component = n5->add_component<Cube_Collider>("collider");

    n5_collider_component->set_dimension(glm::vec3(1, 1, 1));
    n5_collider_component->trigger = true;


    // ---------------------- Wall Collider1 ----------------------

    std::shared_ptr<Cube_Collider> wall_collider_component1 = wall1->add_component<Cube_Collider>("collider");

    wall_collider_component1->set_dimension(glm::vec3(0.45f, 1, 25.5f));
    wall_collider_component1->static_object = true;


    // ---------------------- Wall Collider2 ----------------------

    std::shared_ptr<Cube_Collider> wall_collider_component2 = wall2->add_component<Cube_Collider>("collider");

    wall_collider_component2->set_dimension(glm::vec3(0.45f, 1, 25.5f));
    wall_collider_component2->static_object = true;


    // ---------------------- Wall Collider3 ----------------------

    std::shared_ptr<Cube_Collider> wall_collider_component3 = wall3->add_component<Cube_Collider>("collider");

    wall_collider_component3->set_dimension(glm::vec3(25.5f, 1, 0.45f));
    wall_collider_component3->static_object = true;


    // ---------------------- Wall Collider4 ----------------------

    std::shared_ptr<Cube_Collider> wall_collider_component4 = wall4->add_component<Cube_Collider>("collider");

    wall_collider_component4->set_dimension(glm::vec3(25.5f, 1, 0.45f));
    wall_collider_component4->static_object = true;


    // ---------------------- Camera Parent ----------------------

    camera->set_parent(*player.get());


    // ---------------------- Robot ----------------------

    std::shared_ptr<Entity> robot = std::make_shared<Entity>("Robot");
    std::shared_ptr<Transform_Component>robot_transform = robot->add_component<Transform_Component>("transform");
    robot_transform->position = Vector3f(4.f, 0.f, 0.f);
    robot_transform->scale = Vector3f(.4f, .4f, .4f);

    std::shared_ptr<Model_Component>robot_component = robot->add_component<Model_Component>("model", "../../../assets/1/robot/eva.obj");

    // controller - dumb robot or intelligent robot.
    //std::shared_ptr<Intelligent_Robot>robot_controller = robot->add_component<Intelligent_Robot>("controller");
    //scene.add_entity_component(robot_controller);
    //robot_controller->start(numbers);

    std::shared_ptr<Robot_Controller> robot_controller = robot->add_component<Robot_Controller>("robot_controller");
    robot_controller->start(sound_component);

    // finish controller
    std::shared_ptr<Finish_Controller> finish_controller2 = robot->add_component<Finish_Controller>("finish_controller");
    finish_controller2->start(walls, hide_entity, hide_shared_entity);

    scene.add_entity(robot);


    // ---------------------- Robot Collider ----------------------

    std::shared_ptr<Cube_Collider> robot_collider = robot->add_component<Cube_Collider>("collider");
    robot_collider->set_dimension(glm::vec3(1, 1, 1));


    // ---------------------- Game Input ----------------------

    std::shared_ptr<Entity> game_input = std::make_shared<Entity>("game_input");
    std::shared_ptr<Game_Input_Handler> game_input_handler = game_input->add_component<Game_Input_Handler>("controller");
    scene.get_message_dispatcher().add(*game_input_handler);
    game_input_handler->set_scene(&scene);

    scene.add_entity(game_input);


    // ---------------------- Light ----------------------

    std::shared_ptr<Entity> light = std::make_shared<Entity>("light");
    std::shared_ptr<Transform_Component>light_transform = light->add_component<Transform_Component>("transform");
    light_transform->position = Vector3f(10.f, 10.f, 10.f);

    std::shared_ptr<Light_Component>light_component = light->add_component<Light_Component>("light");
    scene.add_entity(light);
}

static void configure2(Scene& scene)
{

    // ---------------------- Colors ----------------------     

    Vector3f blue = Vector3f(0.48f, 0.73f, 0.98f);
    Vector3f pink = Vector3f(0.96f, 0.25f, 0.5f);
    Vector3f green = Vector3f(0.23f, 0.73f, 0.24f);
    Vector3f mint = Vector3f(0.89f, 0.96f, 0.91f);

    Vector3f white = Vector3f(1.0f, 1.0f, 1.0f);
    Vector3f grey = Vector3f(0.5f, 0.5f, 0.5f);
    Vector3f black = Vector3f(0.0f, 0.0f, 0.0f);
    Vector3f shadow_grey = Vector3f(0.375f, 0.38f, 0.38f);
    Vector3f pinstripe = Vector3f(0.335f, 0.32f, 0.34f);
    Vector3f onyx_grey = Vector3f(0.199f, 0.199f, 0.199f);
    Vector3f dark_charcoal_grey = Vector3f(0.2f, 0.218f, 0.22f);


    // ---------------------- Background ----------------------     

    std::shared_ptr<Entity> background = std::make_shared<Entity>("background");
    std::shared_ptr<Transform_Component> background_transform = background->add_component<Transform_Component>("transform");
    background_transform->position = Vector3f(0.0f, 0.0f, -10.f);
    background_transform->scale = Vector3f(100.0f, 100.0f, 1.0f);

    std::shared_ptr<Model_Component> background_model = background->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    background_model->set_material_color(onyx_grey);

    scene.add_entity(background);

    // ---------------------- Layers ----------------------     
    enum Category : uint16_t
    {
        GROUND = 0b0000000000000001,
        COLUMN = 0b0000000000000010,
        OTHER = 0b0000000000000100
    } ground{ GROUND }, column{ COLUMN }, other{ OTHER };


    // ---------------------- Floor1 ----------------------     

    std::shared_ptr<Entity> floor1 = std::make_shared<Entity>("floor1");
    std::shared_ptr<Transform_Component> floor_transform1 = floor1->add_component<Transform_Component>("transform");
    floor_transform1->position = Vector3f(-12.6f, 0.0f, 0.0f);
    floor_transform1->scale = Vector3f(1.5f, 1.5f, 1.5f);

    std::shared_ptr<Model_Component> floor_model1 = floor1->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    floor_model1->set_material_color(blue);

    std::shared_ptr<Rigid_Body_2D_Component> floor_rigid_body1 = floor1->add_component<Rigid_Body_2D_Component>("rigid_body");
    floor_rigid_body1->set_type(Rigid_Body_Type::Static);

    std::shared_ptr<Box_2D_Shape> floor_shape1 = std::make_shared<Box_2D_Shape>();

    floor_shape1->flag = ground;
    floor_shape1->width = 1.4675f;
    floor_shape1->height = 1.3f;

    floor_shape1->density = 1.00f;
    floor_shape1->restitution = 0.75f;
    floor_shape1->friction = 0.50f;

    floor_rigid_body1->add_shape(floor_shape1);

    scene.add_entity(floor1);


    // ---------------------- Ramp1 ----------------------     

    std::shared_ptr<Entity> ramp1 = std::make_shared<Entity>("ramp1");
    std::shared_ptr<Transform_Component> ramp_transform1 = ramp1->add_component<Transform_Component>("transform");
    ramp_transform1->position = Vector3f(-6.77f, -0.15f, 0.0f);
    ramp_transform1->scale = Vector3f(1.75f, 1.75f, 1.5f);

    std::shared_ptr<Model_Component> ramp_model1 = ramp1->add_component<Model_Component>("model", "../../../assets/2/ramp/001.obj");
    ramp_model1->set_material_color(blue);

    std::shared_ptr<Rigid_Body_2D_Component> ramp_rigid_body1 = ramp1->add_component<Rigid_Body_2D_Component>("rigid_body");
    ramp_rigid_body1->set_type(Rigid_Body_Type::Static);
    std::shared_ptr<Chain_2D_Shape> ramp_shape1 = std::make_shared<Chain_2D_Shape>();

    std::vector<Vector2f> ramp_vertex1 
    {
        Vector2f(-11.1f, -1.50f),
        Vector2f(-1.475f, -1.50f),
        Vector2f(-1.475f, 0.10f),
        Vector2f(-2.1f, -0.1f),
        Vector2f(-3.1f, -0.31f),
        Vector2f(-4.1f, -0.435f),
        Vector2f(-5.1f, -0.51f),
        Vector2f(-6.1f, -0.52f),
        Vector2f(-7.1f, -0.475f),
        Vector2f(-8.1f, -0.30f),
        Vector2f(-9.1f, 0.05f),
        Vector2f(-10.1f, 0.65f),
        Vector2f(-11.1f, 1.435f),
    };

    ramp_shape1->flag = ground;
    ramp_shape1->center = Vector2f(6.55f, 0.f);
    ramp_shape1->points = ramp_vertex1;
    ramp_shape1->density = 1.00f;
    ramp_shape1->restitution = 0.75f;
    ramp_shape1->friction = 0.50f;

    ramp_rigid_body1->add_shape(ramp_shape1);

    scene.add_entity(ramp1);


    // ---------------------- Ramp2 ----------------------     

    std::shared_ptr<Entity> ramp2 = std::make_shared<Entity>("ramp2");
    std::shared_ptr<Transform_Component> ramp_transform2 = ramp2->add_component<Transform_Component>("transform");
    ramp_transform2->position = Vector3f(7.85f, -0.15f, 0.0f);
    ramp_transform2->scale = Vector3f(1.8f, 1.75f, 1.0f);

    std::shared_ptr<Model_Component> ramp_model2 = ramp2->add_component<Model_Component>("model", "../../../assets/2/ramp/002.obj");
    ramp_model2->set_material_color(blue);

    std::shared_ptr<Rigid_Body_2D_Component> ramp_rigid_body2 = ramp2->add_component<Rigid_Body_2D_Component>("rigid_body");
    ramp_rigid_body2->set_type(Rigid_Body_Type::Static);
    std::shared_ptr<Polygon_2D_Shape> ramp_shape2 = std::make_shared<Polygon_2D_Shape>();

    std::vector<Vector2f> ramp_vertex2
    {
        Vector2f(3.4f, -1.50f),
        Vector2f(13.25f, -1.50f),
        Vector2f(13.25f, -0.2f),
        Vector2f(3.4f, -1.1f),
    };

    ramp_shape2->flag = ground;
    ramp_shape2->center = Vector2f(-7.85f, 0.f);
    ramp_shape2->points = ramp_vertex2;
    ramp_shape2->density = 1.00f;
    ramp_shape2->restitution = 0.75f;
    ramp_shape2->friction = 0.50f;

    ramp_rigid_body2->add_shape(ramp_shape2);

    scene.add_entity(ramp2);


    // ---------------------- Ramp3 ----------------------     

    std::shared_ptr<Entity> ramp3 = std::make_shared<Entity>("ramp3");
    std::shared_ptr<Transform_Component> ramp_transform3 = ramp3->add_component<Transform_Component>("transform");
    ramp_transform3->position = Vector3f(7.85f, -0.15f, 1.0f);
    ramp_transform3->scale = Vector3f(1.8f, 1.75f, 1.0f);

    std::shared_ptr<Model_Component> ramp_model3 = ramp3->add_component<Model_Component>("model", "../../../assets/2/ramp/003.obj");
    ramp_model3->set_material_color(green);

    scene.add_entity(ramp3);


    // ---------------------- Lift ----------------------     

    std::shared_ptr<Entity> lift = std::make_shared<Entity>("lift");
    std::shared_ptr<Transform_Component> lift_transform = lift->add_component<Transform_Component>("transform");
    lift_transform->position = Vector3f(0.95f, -5.5f, 0.0f);

    std::shared_ptr<Rigid_Body_2D_Component> lift_rigid_body = lift->add_component<Rigid_Body_2D_Component>("rigid_body");
    lift_rigid_body->set_type(Rigid_Body_Type::Kinematic);

    std::shared_ptr<Box_2D_Shape> lift_shape = std::make_shared<Box_2D_Shape>();

    lift_shape->flag = ground;
    lift_shape->center = Vector2f(0.0f, -0.18f);
    lift_shape->width = 2.4f;
    lift_shape->height = 0.225f;

    lift_shape->density = 1.00f;
    lift_shape->restitution = 0.75f;
    lift_shape->friction = 0.50f;

    lift_rigid_body->add_shape(lift_shape);

    std::shared_ptr<Lift_Controller> lift_controller = lift->add_component<Lift_Controller>("lift_controller");
    lift_controller->start(lift_rigid_body, Vector3f(0.95f, -1.35f, 0.f), Vector3f(0.95f, 5.5f, 0.f));
    scene.add_entity(lift);


    std::shared_ptr<Entity> lift_floor = std::make_shared<Entity>("lift_floor");
    std::shared_ptr<Transform_Component> lift_floor_transform = lift_floor->add_component<Transform_Component>("transform");
    lift_floor->set_parent(*lift.get());

    lift_floor_transform->position = Vector3f(0.0f, 0.0f, 0.0f);
    lift_floor_transform->scale = Vector3f(2.4f, 0.23f, 1.f);

    std::shared_ptr<Model_Component> lift_floor_model = lift_floor->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    lift_floor_model->set_material_color(pink);

    scene.add_entity(lift_floor);

    std::shared_ptr<Entity> lift_column = std::make_shared<Entity>("lift_column");
    std::shared_ptr<Transform_Component> lift_column_transform = lift_column->add_component<Transform_Component>("transform");
    lift_column->set_parent(*lift.get());

    lift_column_transform->position = Vector3f(00.f, -10.0f, 0.0f);
    lift_column_transform->scale = Vector3f(0.23f, 10.0f, 1.0f);

    std::shared_ptr<Model_Component> lift_column_model = lift_column->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    lift_column_model->set_material_color(pink);
    scene.add_entity(lift_column);


    // lift collider

    std::shared_ptr<Entity> lift_collider = std::make_shared<Entity>("lift_floor");
    std::shared_ptr<Transform_Component> lift_collider_transform = lift_collider->add_component<Transform_Component>("transform");
    lift_floor->set_parent(*lift.get());

    lift_collider_transform->position = Vector3f(0.0f, 0.0f, 0.0f);
    lift_collider_transform->scale = Vector3f(2.4f, 0.23f, 1.f);

    std::shared_ptr<Rigid_Body_2D_Component> lift_collider_rigid_body = lift_collider->add_component<Rigid_Body_2D_Component>("rigid_body");
    lift_collider_rigid_body->set_type(Rigid_Body_Type::Static);
    lift_collider_rigid_body->set_trigger(true);
    lift_collider_rigid_body->enable_continuos_collision(true);

    std::shared_ptr<Box_2D_Shape> lift_collider_shape = std::make_shared<Box_2D_Shape>();

    lift_collider_shape->flag = ground;
    lift_collider_shape->center = Vector2f(0.0f, 0.2f);
    lift_collider_shape->width = 2.4f;
    lift_collider_shape->height = 0.25f;

    lift_collider_shape->density = 1.00f;
    lift_collider_shape->restitution = 0.75f;
    lift_collider_shape->friction = 0.50f;

    lift_collider_rigid_body->add_shape(lift_collider_shape);

    std::shared_ptr<Lift_Collider_Controller> lift_collider_controller = lift_collider->add_component<Lift_Collider_Controller>("lift_floor_controller");
    lift_collider_controller->start(lift_controller);
    scene.add_entity(lift_collider);


    // ---------------------- Container ----------------------     

    std::shared_ptr<Entity> container = std::make_shared<Entity>("container");
    std::shared_ptr<Transform_Component> container_transform = container->add_component<Transform_Component>("transform");
    container_transform->position = Vector3f(-2.9f, 5.5f, 0.0f);
    scene.add_entity(container);


    std::shared_ptr<Rigid_Body_2D_Component> container_rigid_body = container->add_component<Rigid_Body_2D_Component>("rigid_body");
    container_rigid_body->set_type(Rigid_Body_Type::Static);

    std::shared_ptr<Box_2D_Shape> container_shape1 = std::make_shared<Box_2D_Shape>();

    container_shape1->flag = ground;
    container_shape1->center = Vector2f(0.0f, -0.18f);
    container_shape1->width = 1.39f;
    container_shape1->height = 0.20f;

    container_shape1->density = 1.00f;
    container_shape1->restitution = 0.75f;
    container_shape1->friction = 0.50f;

    container_rigid_body->add_shape(container_shape1);

    std::shared_ptr<Box_2D_Shape> container_shape2 = std::make_shared<Box_2D_Shape>();

    container_shape2->flag = ground;
    container_shape2->set_degrees(45.f);
    container_shape2->center = Vector2f(-2.25f, -1.2f);
    container_shape2->width = 1.4f;
    container_shape2->height = 0.20f;

    container_shape2->density = 1.00f;
    container_shape2->restitution = 0.75f;
    container_shape2->friction = 0.50f;

    container_rigid_body->add_shape(container_shape2);


    std::shared_ptr<Box_2D_Shape> container_shape3 = std::make_shared<Box_2D_Shape>();

    container_shape3->flag = ground;
    container_shape3->set_degrees(-45.f);
    container_shape3->center = Vector2f(-3.95f, -1.2f);
    container_shape3->width = 1.4f;
    container_shape3->height = 0.20f;

    container_shape3->density = 1.00f;
    container_shape3->restitution = 0.75f;
    container_shape3->friction = 0.50f;

    container_rigid_body->add_shape(container_shape3);


    std::shared_ptr<Entity> container_floor1 = std::make_shared<Entity>("container_floor1");
    std::shared_ptr<Transform_Component> container_floor_transform1 = container_floor1->add_component<Transform_Component>("transform");
    container_floor1->set_parent(*container.get());

    container_floor_transform1->position = Vector3f(0.0f, 0.0f, 0.0f);
    container_floor_transform1->scale = Vector3f(1.4f, 0.23f, 1.0f);

    std::shared_ptr<Model_Component> container_floor_model1 = container_floor1->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    container_floor_model1->set_material_color(blue);

    scene.add_entity(container_floor1);


    std::shared_ptr<Entity> container_floor2 = std::make_shared<Entity>("container_floor2");
    std::shared_ptr<Transform_Component> container_floor_transform2 = container_floor2->add_component<Transform_Component>("transform");
    container_floor2->set_parent(*container.get());

    container_floor_transform2->position = Vector3f(-2.25f, -0.95f, 0.0f);
    container_floor_transform2->scale = Vector3f(1.4f, 0.23f, 1.0f);
    container_floor_transform2->set_rotation_degrees(Vector3f(0.0f, 0.0f, 45.0f));

    std::shared_ptr<Model_Component> container_floor_model2 = container_floor2->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    container_floor_model2->set_material_color(blue);

    scene.add_entity(container_floor2);


    std::shared_ptr<Entity> container_floor3 = std::make_shared<Entity>("container_floor3");
    std::shared_ptr<Transform_Component> container_floor_transform3 = container_floor3->add_component<Transform_Component>("transform");
    container_floor3->set_parent(*container.get());

    container_floor_transform3->position = Vector3f(-3.95f, -0.95f, 0.0f);
    container_floor_transform3->scale = Vector3f(1.4f, 0.23f, 1.0f);
    container_floor_transform3->set_rotation_degrees(Vector3f(0.0f, 0.0f, -45.0f));

    std::shared_ptr<Model_Component> container_floor_model3 = container_floor3->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    container_floor_model3->set_material_color(blue);

    scene.add_entity(container_floor3);


    std::shared_ptr<Entity> container_trigger = std::make_shared<Entity>("container_trigger");
    std::shared_ptr<Transform_Component> container_trigger_transform = container_trigger->add_component<Transform_Component>("transform");
    container_trigger->set_parent(*container.get());

    container_trigger_transform->position = Vector3f(-3.1f, -0.4f, -1.0f);
    container_trigger_transform->scale = Vector3f(2.1f, 1.1f, 1.0f);
    container_trigger_transform->set_rotation_degrees(Vector3f(0.0f, 0.0f, 180.f));

    std::shared_ptr<Model_Component> container_trigger_model = container_trigger->add_component<Model_Component>("model", "../../../assets/2/standar/triangle.obj");
    container_trigger_model->set_material_color(mint);

    std::shared_ptr<Rigid_Body_2D_Component> container_trigger_rigid_body = container_trigger->add_component<Rigid_Body_2D_Component>("rigid_body");
    container_trigger_rigid_body->set_type(Rigid_Body_Type::Static);
    container_trigger_rigid_body->set_trigger(true);

    std::shared_ptr<Polygon_2D_Shape> container_trigger_shape = std::make_shared<Polygon_2D_Shape>();

    std::vector<Vector2f> container_trigger_vertex
    {
        Vector2f(-1.65f, 0.f),
        Vector2f(0.f, 1.5f),
        Vector2f(1.65f, 0.f),
    };

    container_trigger_shape->flag = ground;
    container_trigger_shape->center = Vector2f(0.f, -0.32f);
    container_trigger_shape->points = container_trigger_vertex;
    container_trigger_shape->density = 1.00f;
    container_trigger_shape->restitution = 0.75f;
    container_trigger_shape->friction = 0.50f;

    container_trigger_rigid_body->add_shape(container_trigger_shape);

    scene.add_entity(container_trigger);


    // ---------------------- Dispenser ----------------------     
    
    std::shared_ptr<Entity> dispenser = std::make_shared<Entity>("dispenser");
    std::shared_ptr<Transform_Component> dispenser_transform = dispenser->add_component<Transform_Component>("transform");
    dispenser_transform->position = Vector3f(8.5f, 4.75f, 0.0f);
    scene.add_entity(dispenser);


    std::shared_ptr<Entity> dispenser_container = std::make_shared<Entity>("dispenser");
    std::shared_ptr<Transform_Component> dispenser_container_transform = dispenser_container->add_component<Transform_Component>("transform");
    dispenser_container->set_parent(*dispenser.get());
    dispenser_container_transform->position = Vector3f(0.f, 0.f, 0.0f);

    std::shared_ptr<Rigid_Body_2D_Component> dispenser_container_rigid_body = dispenser_container->add_component<Rigid_Body_2D_Component>("rigid_body");
    dispenser_container_rigid_body->set_type(Rigid_Body_Type::Dynamic);
    dispenser_container_rigid_body->enable_continuos_collision(true);

    scene.add_entity(dispenser_container);

    std::shared_ptr<Box_2D_Shape> container2_shape1 = std::make_shared<Box_2D_Shape>();

    container2_shape1->set_degrees(45.f);
    container2_shape1->flag = ground;
    container2_shape1->center = Vector2f(0.825f, -1.2f);
    container2_shape1->width = 1.2f;
    container2_shape1->height = 0.20f;

    container2_shape1->density = 1.00f;
    container2_shape1->restitution = 0.75f;
    container2_shape1->friction = 0.50f;

    dispenser_container_rigid_body->add_shape(container2_shape1);

    std::shared_ptr<Box_2D_Shape> container2_shape2 = std::make_shared<Box_2D_Shape>();

    container2_shape2->set_degrees(-45.f);
    container2_shape2->flag = ground;
    container2_shape2->center = Vector2f(-0.825f, -1.2f);
    container2_shape2->width = 1.2f;
    container2_shape2->height = 0.20f;

    container2_shape2->density = 1.00f;
    container2_shape2->restitution = 0.75f;
    container2_shape2->friction = 0.50f;

    dispenser_container_rigid_body->add_shape(container2_shape2);

    std::shared_ptr<Entity> dispenser_container1 = std::make_shared<Entity>("dispenser_container1");
    std::shared_ptr<Transform_Component> dispenser_container_transform1 = dispenser_container1->add_component<Transform_Component>("transform");
    dispenser_container1->set_parent(*dispenser_container.get());

    dispenser_container_transform1->position = Vector3f(1.0f, -0.85f, 0.0f);
    dispenser_container_transform1->scale = Vector3f(1.2f, 0.23f, 1.0f);
    dispenser_container_transform1->set_rotation_degrees(Vector3f(0.0f, 0.0f, 45.0f));

    std::shared_ptr<Model_Component> dispenser_container_model1 = dispenser_container1->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    dispenser_container_model1->set_material_color(blue);
    scene.add_entity(dispenser_container1);


    std::shared_ptr<Entity> dispenser_container2 = std::make_shared<Entity>("dispenser_container2");
    std::shared_ptr<Transform_Component> dispenser_container_transform2 = dispenser_container2->add_component<Transform_Component>("transform");
    dispenser_container2->set_parent(*dispenser_container.get());

    dispenser_container_transform2->position = Vector3f(-1.0f, -0.85f, 0.0f);
    dispenser_container_transform2->scale = Vector3f(1.2f, 0.23f, 1.0f);
    dispenser_container_transform2->set_rotation_degrees(Vector3f(0.0f, 0.0f, -45.0f));

    std::shared_ptr<Model_Component> dispenser_container_model2 = dispenser_container2->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    dispenser_container_model2->set_material_color(blue);
    scene.add_entity(dispenser_container2);


    std::shared_ptr<Entity> dispenser_column = std::make_shared<Entity>("dispenser_column");
    std::shared_ptr<Transform_Component> dispenser_column_transform = dispenser_column->add_component<Transform_Component>("transform");
    dispenser_column->set_parent(*dispenser.get());

    dispenser_column_transform->position = Vector3f(0.0f, -3.5f, 0.0f);
    dispenser_column_transform->scale = Vector3f(0.23f, 2.0f, 1.0f);

    std::shared_ptr<Model_Component> dispenser_column_model = dispenser_column->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    dispenser_column_model->set_material_color(blue);

    std::shared_ptr<Rigid_Body_2D_Component> column_rigid_body = dispenser_column->add_component<Rigid_Body_2D_Component>("rigid_body");
    column_rigid_body->set_type(Rigid_Body_Type::Static);

    std::shared_ptr<Box_2D_Shape> container2_shape3 = std::make_shared<Box_2D_Shape>();

    container2_shape3->center = Vector2f(0.1f, 0.f);
    container2_shape3->flag = column;
    container2_shape3->width = 0.2f;
    container2_shape3->height = 2.0f;

    container2_shape3->density = 1.00f;
    container2_shape3->restitution = 0.75f;
    container2_shape3->friction = 0.50f;

    column_rigid_body->add_shape(container2_shape3);

    scene.add_entity(dispenser_column);


    std::shared_ptr<Entity> container_trigger2 = std::make_shared<Entity>("container_trigger");
    std::shared_ptr<Transform_Component> container_trigger_transform2 = container_trigger2->add_component<Transform_Component>("transform");
    container_trigger2->set_parent(*dispenser.get());

    container_trigger_transform2->position = Vector3f(3.25f, -4.5f, 1.0f);
    container_trigger_transform2->scale = Vector3f(2.1f, 1.1f, 1.0f);
    container_trigger_transform2->set_rotation_degrees(Vector3f(0.0f, 0.0f, 5.f));

    //std::shared_ptr<Model_Component> container_trigger_model2 = container_trigger2->add_component<Model_Component>("model", "../../../assets/2/standar/triangle.obj");
    //container_trigger_model2->set_material_color(mint);

    std::shared_ptr<Rigid_Body_2D_Component> container_trigger_rigid_body2 = container_trigger2->add_component<Rigid_Body_2D_Component>("rigid_body");
    container_trigger_rigid_body2->set_type(Rigid_Body_Type::Static);
    container_trigger_rigid_body2->enable_continuos_collision(true);
    container_trigger_rigid_body2->set_trigger(true);

    std::shared_ptr<Polygon_2D_Shape> container_trigger_shape2 = std::make_shared<Polygon_2D_Shape>();

    std::vector<Vector2f> container_trigger_vertex2
    {
        Vector2f(-1.65f, 0.f),
        Vector2f(0.f, 1.5f),
        Vector2f(1.65f, 0.f),
    };

    container_trigger_shape2->flag = ground;
    container_trigger_shape2->center = Vector2f(0.f, -0.32f);
    container_trigger_shape2->points = container_trigger_vertex2;
    container_trigger_shape2->density = 1.00f;
    container_trigger_shape2->restitution = 0.75f;
    container_trigger_shape2->friction = 0.50f;

    container_trigger_rigid_body2->add_shape(container_trigger_shape2);

    std::shared_ptr<Revolute_Joint_2D_Component> dispenser_revolute_joint = container_trigger2->add_component<Revolute_Joint_2D_Component>
    (
        "revolute_joint_component4",
        column_rigid_body,
        dispenser_container_rigid_body,
        Vector2f(0.f, 2.f),
        Vector2f(0.f, -1.75f)
    );

    std::shared_ptr<Dispenser> dispenser_controller = container_trigger2->add_component<Dispenser>("dispenser");
    dispenser_controller->start(dispenser_revolute_joint, lift_controller);

    scene.add_entity(container_trigger2);


    // ---------------------- Car ----------------------

    std::shared_ptr<Entity> car = std::make_shared<Entity>("car");
    std::shared_ptr<Transform_Component> car_transform = car->add_component<Transform_Component>("transform");
    car_transform->position = Vector3f(-12.5f, 2.25f, 1.0f);
    car_transform->scale = Vector3f(1.2f, 0.15f, 1.0f);

    std::shared_ptr<Model_Component> car_model = car->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    car_model->set_material_color(blue);

    std::shared_ptr<Rigid_Body_2D_Component> car_rigid_body = car->add_component<Rigid_Body_2D_Component>("rigid_body");
    car_rigid_body->set_type(Rigid_Body_Type::Dynamic);
    car_rigid_body->enable_continuos_collision(true);
    std::shared_ptr<Box_2D_Shape> car_shape = std::make_shared<Box_2D_Shape>();

    car_shape->width = 1.35f;
    car_shape->flag = ground;
    car_shape->colide_flag = ground;
    car_shape->height = 0.315f;
    car_shape->density = 10.00f;
    car_shape->restitution = 0.0f;
    car_shape->friction = 0.50f;

    car_rigid_body->add_shape(car_shape);


    scene.add_entity(car);

    std::shared_ptr<Entity> wheel1 = std::make_shared<Entity>("wheel1");
    std::shared_ptr<Transform_Component> wheel_transform1 = wheel1->add_component<Transform_Component>("transform");
    wheel_transform1->position = Vector3f(car_transform->position.x, car_transform->position.y-0.5f, 2.0f);
    wheel_transform1->scale = Vector3f(0.25f, 0.25f, 1.0f);

    std::shared_ptr<Model_Component> wheel_model1 = wheel1->add_component<Model_Component>("model", "../../../assets/2/standar/circle.obj");
    wheel_model1->set_material_color(pink);

    std::shared_ptr<Rigid_Body_2D_Component> wheel_rigid_body1 = wheel1->add_component<Rigid_Body_2D_Component>("rigid_body");
    wheel_rigid_body1->enable_continuos_collision(true);
    wheel_rigid_body1->set_type(Rigid_Body_Type::Dynamic);
    std::shared_ptr<Circle_2D_Shape> wheel_shape1 = std::make_shared<Circle_2D_Shape>();

    wheel_shape1->radius = 0.3f;
    wheel_shape1->density = 5.00f;
    wheel_shape1->restitution = 0.75f;
    wheel_shape1->friction = 0.50f;

    wheel_rigid_body1->add_shape(wheel_shape1);

    scene.add_entity(wheel1);

    std::shared_ptr<Entity> wheel2 = std::make_shared<Entity>("wheel2");
    std::shared_ptr<Transform_Component> wheel_transform2 = wheel2->add_component<Transform_Component>("transform");
    wheel_transform2->position = Vector3f(car_transform->position.x, car_transform->position.y- 0.5f, 2.0f);
    wheel_transform2->scale = Vector3f(0.25f, 0.25f, 1.0f);

    std::shared_ptr<Model_Component> wheel_model2 = wheel2->add_component<Model_Component>("model", "../../../assets/2/standar/circle.obj");
    wheel_model2->set_material_color(pink);

    std::shared_ptr<Rigid_Body_2D_Component> wheel_rigid_body2 = wheel2->add_component<Rigid_Body_2D_Component>("rigid_body");
    wheel_rigid_body2->enable_continuos_collision(true);
    wheel_rigid_body2->set_type(Rigid_Body_Type::Dynamic);
    std::shared_ptr<Circle_2D_Shape> wheel_shape2 = std::make_shared<Circle_2D_Shape>();

    wheel_shape2->radius = 0.3f;
    wheel_shape2->density = 5.00f;
    wheel_shape2->restitution = 0.75f;
    wheel_shape2->friction = 0.50f;

    wheel_rigid_body2->add_shape(wheel_shape2);

    scene.add_entity(wheel2);


    // ---------------------- basket ----------------------

    std::shared_ptr<Entity> basket = std::make_shared<Entity>("basket");
    std::shared_ptr<Transform_Component> basket_transform = basket->add_component<Transform_Component>("transform");
    basket_transform->position = Vector3f(car_transform->position.x, car_transform->position.y + 0.5f, 1.0f);
    basket_transform->set_rotation_degrees(Vector3f(0.f, 0.f, 0.f));

    scene.add_entity(basket);


    std::shared_ptr<Entity> basket_rectangle1 = std::make_shared<Entity>("basket_rectangle1");
    std::shared_ptr<Transform_Component> basket_rectangle_transform1 = basket_rectangle1->add_component<Transform_Component>("transform");
    basket_rectangle1->set_parent(*basket.get());
    basket_rectangle_transform1->position = Vector3f(0.f, 0.0f, 0.f);
    basket_rectangle_transform1->scale = Vector3f(1.2f, 0.05f, 1.0f);

    std::shared_ptr<Model_Component> basket_rectangle_model1 = basket_rectangle1->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    basket_rectangle_model1->set_material_color(blue);

    scene.add_entity(basket_rectangle1);


    std::shared_ptr<Entity> basket_rectangle2 = std::make_shared<Entity>("basket_rectangle2");
    std::shared_ptr<Transform_Component> basket_rectangle_transform2 = basket_rectangle2->add_component<Transform_Component>("transform");
    basket_rectangle2->set_parent(*basket.get());
    basket_rectangle_transform2->position = Vector3f(-1.15f, 0.45f, 0.0f);
    basket_rectangle_transform2->scale = Vector3f(0.05f, 0.4f, 1.0f);

    std::shared_ptr<Model_Component> basket_rectangle_model2 = basket_rectangle2->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    basket_rectangle_model2->set_material_color(blue);

    scene.add_entity(basket_rectangle2);


    std::shared_ptr<Entity> basket_rectangle3 = std::make_shared<Entity>("basket_rectangle3");
    std::shared_ptr<Transform_Component> basket_rectangle_transform3 = basket_rectangle3->add_component<Transform_Component>("transform");
    basket_rectangle3->set_parent(*basket.get());
    basket_rectangle_transform3->position = Vector3f(1.15f, 0.45f, 0.0f);
    basket_rectangle_transform3->scale = Vector3f(0.05f, 0.4f, 1.0f);

    std::shared_ptr<Model_Component> basket_rectangle_model3 = basket_rectangle3->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    basket_rectangle_model3->set_material_color(blue);

    scene.add_entity(basket_rectangle3);


    // rigidbody
    std::shared_ptr<Rigid_Body_2D_Component> basket_rigid_body = basket->add_component<Rigid_Body_2D_Component>("rigid_body");
    basket_rigid_body->set_type(Rigid_Body_Type::Dynamic);
    basket_rigid_body->enable_continuos_collision(true);

    std::shared_ptr<Box_2D_Shape> basket_shape1 = std::make_shared<Box_2D_Shape>();
    basket_shape1->center = Vector2f(0.f, -0.175f);
    basket_shape1->width = 1.2f;
    basket_shape1->height = 0.05f;
    basket_shape1->density = 5.00f;
    basket_shape1->restitution = 0.75f;
    basket_shape1->friction = 0.50f;

    basket_rigid_body->add_shape(basket_shape1);

    std::shared_ptr<Box_2D_Shape> basket_shape2 = std::make_shared<Box_2D_Shape>();
    basket_shape2->center = Vector2f(-1.3f, 0.45f);
    basket_shape2->width = 0.05f;
    basket_shape2->height = 0.525f;
    basket_shape2->density = 1.00f;
    basket_shape2->restitution = 0.75f;
    basket_shape2->friction = 0.50f;

    basket_rigid_body->add_shape(basket_shape2);

    std::shared_ptr<Box_2D_Shape> basket_shape3 = std::make_shared<Box_2D_Shape>();
    basket_shape3->center = Vector2f(1.3f, 0.45f);
    basket_shape3->width = 0.05f;
    basket_shape3->height = 0.525f;
    basket_shape3->density = 1.00f;
    basket_shape3->restitution = 0.75f;
    basket_shape3->friction = 0.50f;

    basket_rigid_body->add_shape(basket_shape3);


    // ---------------------- joints ----------------------

    std::shared_ptr<Entity> joint = std::make_shared<Entity>("joint");
    std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint1 = joint->add_component<Revolute_Joint_2D_Component>
    (
        "revolute_joint_component1", 
        car_rigid_body,
        wheel_rigid_body1,
        Vector2f(0.75f, -0.25f),
        Vector2f(0)
    );
    std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint2 = joint->add_component<Revolute_Joint_2D_Component>
    (
        "revolute_joint_component2",
        car_rigid_body,
        wheel_rigid_body2,
        Vector2f(-0.75f, -0.25f),
        Vector2f(0)
    );
    std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint3 = joint->add_component<Revolute_Joint_2D_Component>
    (
        "revolute_joint_component3",
        car_rigid_body,
        basket_rigid_body,
        Vector2f(-1.275f, 0.3f),
        Vector2f(-1.275f, 0.0f)
    );
    scene.add_entity(joint);


    // ---------------------- controller ----------------------
   
    std::shared_ptr<Car_Controller> car_controller = car->add_component<Car_Controller>("controller");
    car_controller->start(car_rigid_body, std::vector{ revolute_joint1, revolute_joint2  }, revolute_joint3);
    scene.get_message_dispatcher().add(*car_controller);


    // ---------------------- Balls ----------------------


    for (int i = 0; i < 8; ++i)
    {
        std::shared_ptr<Entity> ball = std::make_shared<Entity>("ball" + std::to_string(i));
        std::shared_ptr<Transform_Component> ball_transform = ball->add_component<Transform_Component>("transform");
        ball_transform->position = Vector3f(8.0f, 4.0f, 5.0f);
        ball_transform->scale = Vector3f(0.3f, 0.3f, 1.0f);

        std::shared_ptr<Model_Component> ball_model = ball->add_component<Model_Component>("model", "../../../assets/2/standar/circle.obj");
        ball_model->set_material_color(green);

        std::shared_ptr<Rigid_Body_2D_Component> ball_rigid_body = ball->add_component<Rigid_Body_2D_Component>("rigid_body");
        ball_rigid_body->set_type(Rigid_Body_Type::Dynamic);
        //ball_rigid_body1->set_center(Vector2f(0.f, 0.15f));

        std::shared_ptr<Circle_2D_Shape> ball_shape = std::make_shared<Circle_2D_Shape>();

        ball_shape->radius = 0.3f;
        ball_shape->density = 1.00f;
        ball_shape->restitution = 0.05f;
        ball_shape->friction = 3.50f;

        ball_rigid_body->add_shape(ball_shape);

        scene.add_entity(ball);
    }


    // ---------------------- Limits ----------------------     
    
    //std::shared_ptr<Entity> limit = std::make_shared<Entity>("rectangle1");
    //std::shared_ptr<Transform_Component> limit_transform = limit->add_component<Transform_Component>("transform");
    //limit_transform->position = Vector3f(0.f, -4.f, 0.f);

    //std::shared_ptr<Rigid_Body_2D_Component> limit_rigid_body = limit->add_component<Rigid_Body_2D_Component>("rigid_body");
    //limit_rigid_body->set_type(Rigid_Body_Type::Static);
    //limit_rigid_body->set_trigger(true);

    //std::shared_ptr<Box_2D_Shape> limit_shape = std::make_shared<Box_2D_Shape>();

    ////rectangle_shape1->center = Vector2f(-2.25f, -1.2f);
    //limit_shape->width = 100.0f;
    //limit_shape->height = 1.f;

    //limit_shape->density = 1.00f;
    //limit_shape->restitution = 0.75f;
    //limit_shape->friction = 0.50f;

    //limit_rigid_body->add_shape(limit_shape);

    //std::shared_ptr<Limits_2D> limit_controller = limit->add_component<Limits_2D>("controller");
    //limit_controller->start
    //(
    //    car_rigid_body, 
    //    wheel_rigid_body1, 
    //    wheel_rigid_body2,
    //    basket_rigid_body, 
    //    car_transform->get_position(), 
    //    wheel_transform1->get_position(), 
    //    wheel_transform2->get_position(),
    //    basket_transform->get_position()
    //);

    //scene.add_entity(limit);


    // ---------------------- Emitter ----------------------

    Emitter_Update emitter_update = [&](std::shared_ptr<Particle> particle, float deltaTime)
    {
        particle->lifespan -= deltaTime;
        particle->transform_component->position.y += 5 * deltaTime;

        particle->transform_component->scale.x = 0.1f - (particle->lifespan / 1.0f) * 0.1f;
        particle->transform_component->scale.y = 0.1f - (particle->lifespan / 1.0f) * 0.1f;
    };


    // ---------------------- Confeti1 ----------------------

    std::shared_ptr<Entity> confeti_generator1 = std::make_shared<Entity>("confeti_generator1");
    std::shared_ptr<Transform_Component> confeti_generator_transform1 = confeti_generator1->add_component<Transform_Component>("transform");
    confeti_generator_transform1->position = Vector3f(-4.0f, 5.6f, 1.0f);
    confeti_generator_transform1->scale = Vector3f(0.1f, 0.125f, 10.0f);

    std::shared_ptr<Model_Component> confeti_generator_model1 = confeti_generator1->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    confeti_generator_model1->set_material_color(black);

    Particle_Properties emitter_properties1;

    emitter_properties1.start_position = confeti_generator_transform1->get_position();
    emitter_properties1.start_rotation = confeti_generator_transform1->get_rotation();
    emitter_properties1.start_scale = Vector3f(0.0f, 0.0f, 1.0f);

    emitter_properties1.lifespan = 0.85f;
    emitter_properties1.spawn_frecuency = 0.1f;
    emitter_properties1.size = 20;

    std::shared_ptr<Emitter> emitter_controller1 = confeti_generator1->add_component<Emitter>("emitter", emitter_properties1, emitter_update);
    scene.add_entity(confeti_generator1);


    // ---------------------- Confeti2 ----------------------

    std::shared_ptr<Entity> confeti_generator2 = std::make_shared<Entity>("confeti_generator1");
    std::shared_ptr<Transform_Component> confeti_generator_transform2 = confeti_generator2->add_component<Transform_Component>("transform");
    confeti_generator_transform2->position = Vector3f(-1.8f, 5.6f, 1.0f);
    confeti_generator_transform2->scale = Vector3f(0.1f, 0.125f, 10.0f);

    std::shared_ptr<Model_Component> confeti_generator_model2 = confeti_generator2->add_component<Model_Component>("model", "../../../assets/2/standar/box.obj");
    confeti_generator_model2->set_material_color(black);
    //ball_rigid_body1->set_center(Vector2f(0.f, 0.15f));

    scene.add_entity(confeti_generator2);

    Particle_Properties emitter_properties2;

    emitter_properties2.start_position = confeti_generator_transform2->get_position();
    emitter_properties2.start_rotation = confeti_generator_transform2->get_rotation();
    emitter_properties2.start_scale = Vector3f(0.0f, 0.0f, 1.0f);

    emitter_properties2.lifespan = 0.85f;
    emitter_properties2.spawn_frecuency = 0.1f;
    emitter_properties2.size = 20;
   
    std::shared_ptr<Emitter> emitter_controller2 = confeti_generator2->add_component<Emitter>("emitter", emitter_properties2, emitter_update);
    scene.add_entity(confeti_generator2);


    // ---------------------- Finish ----------------------     

    std::shared_ptr<Finish_2D_Scene> finish_controller = container_trigger->add_component<Finish_2D_Scene>("controller");
    finish_controller->start({ emitter_controller1 , emitter_controller2 });


    // ---------------------- Camera ----------------------

    std::shared_ptr<Entity> camera = std::make_shared<Entity>("camera");

    std::shared_ptr<Camera_Component>camera_component = camera->add_component<Camera_Component>("camera");
    camera_component->set_orthographic(true);

    std::shared_ptr<Transform_Component> camera_transform = camera->add_component<Transform_Component>("transform");
    float aspect = 800.f / 600.f;
    camera_component->set(10.f, 1.f, 70.f, aspect);

    std::shared_ptr<Transform_Component> camera_transform_component = camera->get_component<Transform_Component>();
    camera_transform_component->position = Vector3f(0.f, 0.f, 15.f);
    scene.add_entity(camera);


    // ------------ Camera Fly - Previsulize Scene ------------

    //std::shared_ptr<Camera_Controller2D> camera_controller = camera->add_component<Camera_Controller2D>("controller");

    //scene.get_message_dispatcher().add(*camera_controller);
    //camera_controller->Start();


    // ---------------------- Light ----------------------

    std::shared_ptr<Entity> light = std::make_shared<Entity>("light");
    std::shared_ptr<Transform_Component>light_transform = light->add_component<Transform_Component>("transform");
    light_transform->position = Vector3f(10.f, 10.f, 10.f);

    std::shared_ptr<Light_Component>light_component = light->add_component<Light_Component>("light");
    scene.add_entity(light);


}

static void configure3(Scene& scene)
{

    // ---------------------- Layers ----------------------     
  /*  enum Category : uint16_t
    {
        GROUND = 0b0000000000000001,
        COLUMN = 0b0000000000000010,
        OTHER = 0b0000000000000100
    } ground{ GROUND }, column{ COLUMN }, other{ OTHER };*/


    // ---------------------- Camera ----------------------

    std::shared_ptr<Entity> camera = std::make_shared<Entity>("camera");

    std::shared_ptr<Camera_Component>camera_component = camera->add_component<Camera_Component>("camera");
    std::shared_ptr<Transform_Component> camera_transform = camera->add_component<Transform_Component>("transform");

    camera_component->set_fov(20.f);
    camera_component->set_near(1.f);
    camera_component->set_far(200.f);
    camera_component->set_aspect_ratio(1.f);

    std::shared_ptr<Transform_Component> camera_transform_component = camera->get_component<Transform_Component>();
    camera_transform_component->position = Vector3f(0.f, 5.f, -5.0f); // 0.f, 2.f, -10.f
    camera_transform_component->set_rotation_degrees(Vector3f(25.f, -90.f, 0.0f)); // 30.f, 180.f, 0.0f

    scene.add_entity(camera);


    // ---------------------- Sphere 3 ----------------------

    std::shared_ptr<Entity> sphere3 = std::make_shared<Entity>("sphere3");
    std::shared_ptr<Transform_Component> sphere_transform3 = sphere3->add_component<Transform_Component>("transform");
    sphere_transform3->position = Vector3f(-8.f, 2.f, 0.f);

    std::shared_ptr<Model_Component> sphere_model3 = sphere3->add_component<Model_Component>("model", "../../../assets/1/standar/stanford-bunny.obj");
    sphere_model3->set_material_color(Vector3f(1, 0, 1));

    std::shared_ptr<Rigid_Body_3D_Component> sphere3_rigid_body = sphere3->add_component<Rigid_Body_3D_Component>("rigid_body");
    std::shared_ptr<Sphere_3D_Shape> sphere3_shape = std::make_shared<Sphere_3D_Shape>();
    sphere3_shape->mass = 1.0f;
    sphere3_shape->radius = 0.15f;

    sphere3_rigid_body->set_mass(1.f);
    sphere3_rigid_body->set_type(Rigid_Body_3D_Component::Type::Dynamic);
    sphere3_rigid_body->create_shape(sphere3_shape);


    // ---------------------- Hinge_Constraint ----------------------

    std::shared_ptr<Hinge_Constraint_3D_Component> hinge_constraint_sphere3 = sphere3->add_component<Hinge_Constraint_3D_Component>("rigid_body");
    hinge_constraint_sphere3->create_constraint(sphere3_rigid_body);

    scene.add_entity(sphere3);


    // ---------------------- Tank ----------------------

    std::shared_ptr<Entity> tank = std::make_shared<Entity>("tank");
    std::shared_ptr<Transform_Component> tank_transform = tank->add_component<Transform_Component>("transform");
    tank_transform->position = Vector3f(0.f, 0.5f, 0.f);
    tank_transform->set_rotation_degrees(Vector3f(0.f, 0.f, 0.f));
    tank_transform->scale = Vector3f(0.5f, 0.5f, 0.5f);

    std::shared_ptr<Model_Component> tank_model = tank->add_component<Model_Component>("model", "../../../assets/1/T-34/T-34-chasis.obj");
    tank_model->set_material_color(Vector3f(0.8f));

    std::shared_ptr<Rigid_Body_3D_Component> tank_rigid_body = tank->add_component<Rigid_Body_3D_Component>("rigid_body");
    std::shared_ptr<Box_3D_Shape> tank_shape = std::make_shared<Box_3D_Shape>();
    tank_shape->mass = 800.f;
    tank_shape->dimension = Vector3f(1.0f, 0.5f, 2.0f);

    tank_rigid_body->set_mass(800.f);
    tank_rigid_body->set_type(Rigid_Body_3D_Component::Type::Dynamic);
    tank_rigid_body->create_shape(tank_shape);

    std::shared_ptr<Vehicle_3D_Component> tank_vehicle = tank->add_component<Vehicle_3D_Component>("vehicle");
    tank_vehicle->add_shape(tank_shape);
    tank_vehicle->create_vehicle(tank_rigid_body);

    std::shared_ptr<Tank_Controller> tank_controller = tank->add_component<Tank_Controller>("controller");
    tank_controller->start(tank_vehicle, tank_rigid_body);
    scene.get_message_dispatcher().add(*tank_controller);

    scene.add_entity(tank);


    // ---------------------- Wheels ----------------------

    // config
    float wheel_radius = 0.5f;
    float wheel_suspension = 0.3f;

    Vector3f wheel_direction(0, -1, 0); // La dirección de la suspensión
    Vector3f wheel_axle(-1, 0, 0); // El eje de la rueda

    tank_vehicle->set_wheel_configuration(wheel_radius, wheel_suspension, wheel_direction, wheel_axle);

    // Dimensiones de las ruedas
    float wheel_width = 0.5f;
    float connection_height = -0.25f;
    float wheel_length = 2.0f;

    Vector3f connection_point;
    // front wheels
    connection_point = Vector3f(tank_shape->dimension.x - (0.3f * wheel_width), connection_height, wheel_length);
    tank_vehicle->add_wheel(connection_point, true);

    connection_point = Vector3f(-tank_shape->dimension.x + (0.3f * wheel_width), connection_height, wheel_length);
    tank_vehicle->add_wheel(connection_point, true);

    // back wheels
    connection_point = Vector3f(-tank_shape->dimension.x + (0.3f * wheel_width), connection_height, -wheel_length);
    tank_vehicle->add_wheel(connection_point, false);

    connection_point = Vector3f(tank_shape->dimension.x - (0.3f * wheel_width), connection_height, -wheel_length);
    tank_vehicle->add_wheel(connection_point, false);

    //tank_vehicle->set_created_wheels_configuration();


    // ------------ Camera Fly - Previsulize Scene ------------

    //std::shared_ptr<Camera_Controller> camera_controller = camera->add_component<Camera_Controller>("controller");

    //scene.get_message_dispatcher().add(*camera_controller);
    //camera_controller->start();

    // ---------------------- Camera Arm ----------------------

    std::shared_ptr<CameraArm_Controller> camera_controller = camera->add_component<CameraArm_Controller>("controller");
    camera_controller->set_arm_length(20.f);
    scene.get_message_dispatcher().add(*camera_controller);

    camera->set_parent(*tank.get());


    // ---------------------- Cannon Spawner ----------------------

    std::vector<std::shared_ptr<Rigid_Body_3D_Component>> cannon_balls;
    for (int i = 0; i < 5; ++i)
    {
        std::shared_ptr<Entity> sphere = std::make_shared<Entity>("cannon_ball" + std::to_string(i));
        std::shared_ptr<Transform_Component> sphere_transform = sphere->add_component<Transform_Component>("transform");
        sphere_transform->position = Vector3f(0.f, -1000.f, 0.f);
        sphere_transform->scale = Vector3f(0.5f, 0.5f, 0.5f);

        std::shared_ptr<Model_Component> sphere_model = sphere->add_component<Model_Component>("model", "../../../assets/1/standar/sphere.obj");
        sphere_model->set_material_color(Vector3f(1));
        std::shared_ptr<Rigid_Body_3D_Component> sphere_rigid_body = sphere->add_component<Rigid_Body_3D_Component>("rigid_body");

        cannon_balls.push_back(sphere_rigid_body);
        scene.add_entity(sphere);
    }
    

    // ---------------------- Cannon ----------------------

    std::shared_ptr<Entity> cannon = std::make_shared<Entity>("cannon");
    std::shared_ptr<Transform_Component> cannon_transform = cannon->add_component<Transform_Component>("transform");
    cannon_transform->position = Vector3f(0.f, 1.25f, 1.8f) + tank_transform->position; //0.f, 2.85f, 1.8f
    cannon_transform->set_rotation_degrees(tank_transform->get_rotation_degrees());
    cannon_transform->scale = tank_transform->scale;

    std::shared_ptr<Model_Component> cannon_model = cannon->add_component<Model_Component>("model", "../../../assets/1/T-34/T-34-cannon.obj");
    cannon_model->set_material_color(Vector3f(0.8f));

    std::shared_ptr<Rigid_Body_3D_Component> cannon_rigid_body = cannon->add_component<Rigid_Body_3D_Component>("rigid_body");
    std::shared_ptr<Box_3D_Shape> cannon_shape = std::make_shared<Box_3D_Shape>();
    cannon_shape->mass = 100.f;
    cannon_shape->dimension = Vector3f(0.75f, 0.25f, 2.9f);

    cannon_rigid_body->set_mass(100.f);
    cannon_rigid_body->set_type(Rigid_Body_3D_Component::Type::Dynamic);
    cannon_rigid_body->create_shape(cannon_shape);

    std::shared_ptr<Generic_Constraint_3D_Component> cannon_generic_constraint = cannon->add_component<Generic_Constraint_3D_Component>("generic_constraint");
    cannon_generic_constraint->create_constraint(tank_rigid_body, cannon_rigid_body, Vector3f(0.f, 1.35f, 0.85f), Vector3f(0));

    Vector3f upper_limit(degrees_to_radians<float>(10.0f), degrees_to_radians<float>(90.f), 0);
    Vector3f lower_limit(-upper_limit.x, -upper_limit.y, 0);

    std::shared_ptr<Cannon_Controller> cannon_controller = cannon->add_component<Cannon_Controller>("controller");
    cannon_controller->start(upper_limit, lower_limit, cannon_rigid_body, tank_rigid_body, camera_controller, cannon_balls);
    scene.get_message_dispatcher().add(*cannon_controller);

    scene.add_entity(cannon);


    // ---------------------- Platafrom ----------------------

    std::shared_ptr<Entity> platafrom = std::make_shared<Entity>("platafrom");
    std::shared_ptr<Transform_Component> platafrom_transform = platafrom->add_component<Transform_Component>("transform");
    platafrom_transform->position = Vector3f(0.f, -0.75f, 11.3f);
    platafrom_transform->scale = Vector3f(5.f, 0.25f, 5.0f);

    std::shared_ptr<Model_Component> platafrom_model = platafrom->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");
    platafrom_model->set_material_color(Vector3f(0, 1, 1));

    std::shared_ptr<Rigid_Body_3D_Component> platafrom_rigid_body = platafrom->add_component<Rigid_Body_3D_Component>("rigid_body");
    std::shared_ptr<Box_3D_Shape> platafrom_shape = std::make_shared<Box_3D_Shape>();
    platafrom_shape->dimension = Vector3f(5.0f, 0.5f, 5.0f);
    platafrom_shape->mass = 10.f;

    platafrom_rigid_body->set_mass(10.f);
    platafrom_rigid_body->set_type(Rigid_Body_3D_Component::Type::Dynamic);
    platafrom_rigid_body->create_shape(platafrom_shape);

    //std::shared_ptr<Slider_Constraint_3D_Component> platafrom_slider_constraint = platafrom->add_component<Slider_Constraint_3D_Component>("slider_constraint");
    //platafrom_slider_constraint->create_constraint(platafrom_rigid_body, Vector3f(0.f), 0.f, 5.f, Vector3f(0,0,1));

    std::shared_ptr<Plataform_Controller> platafrom_controller = platafrom->add_component<Plataform_Controller>("controller");
    platafrom_controller->start(platafrom_rigid_body, Vector3f(0.f), Vector3f(0.f, 0.f, 7.f));

    scene.add_entity(platafrom);


    // ---------------------- Floor1 ----------------------

    std::shared_ptr<Entity> floor = std::make_shared<Entity>("floor");
    std::shared_ptr<Transform_Component> floor_transform = floor->add_component<Transform_Component>("transform");
    floor_transform->position = Vector3f(0.f, -0.65f, 0.f);
    floor_transform->scale = Vector3f(2.0f, 1.f, 1.0f);

    std::shared_ptr<Model_Component> floor_model = floor->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    std::shared_ptr<Rigid_Body_3D_Component> floor_rigid_body = floor->add_component<Rigid_Body_3D_Component>("rigid_body");
    floor_rigid_body->set_type(Rigid_Body_3D_Component::Type::Static);

    std::shared_ptr<Box_3D_Shape> floor_shape = std::make_shared<Box_3D_Shape>();
    floor_shape->dimension = Vector3f(12.5f, 0.5f, 6.0f);

    floor_rigid_body->set_mass(0.f);
    floor_rigid_body->create_shape(floor_shape);

    scene.add_entity(floor);


    // ---------------------- Floor2 ----------------------

    std::shared_ptr<Entity> floor2 = std::make_shared<Entity>("floor2");
    std::shared_ptr<Transform_Component> floor_transform2 = floor2->add_component<Transform_Component>("transform");
    floor_transform2->position = Vector3f(0.f, -0.65f, 31.f);
    floor_transform2->scale = Vector3f(2.0f, 1.f, 1.25f);

    std::shared_ptr<Model_Component> floor_model2 = floor2->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    std::shared_ptr<Rigid_Body_3D_Component> floor_rigid_body2 = floor2->add_component<Rigid_Body_3D_Component>("rigid_body");
    floor_rigid_body2->set_type(Rigid_Body_3D_Component::Type::Static);

    std::shared_ptr<Box_3D_Shape> floor_shape2 = std::make_shared<Box_3D_Shape>();
    floor_shape2->dimension = Vector3f(12.5f, 0.5f, 11.5f);

    floor_rigid_body2->set_mass(0.f);
    floor_rigid_body2->create_shape(floor_shape2);

    scene.add_entity(floor2);


    // ---------------------- Floor3 ----------------------

    std::shared_ptr<Entity> floor3 = std::make_shared<Entity>("floor3");
    std::shared_ptr<Transform_Component> floor_transform3 = floor3->add_component<Transform_Component>("transform");
    floor_transform3->position = Vector3f(0.f, -0.65f, 60.f);
    floor_transform3->scale = Vector3f(2.0f, 1.f, 1.0f);

    std::shared_ptr<Model_Component> floor_model3 = floor3->add_component<Model_Component>("model", "../../../assets/1/standar/floor.obj");

    std::shared_ptr<Rigid_Body_3D_Component> floor_rigid_body3 = floor3->add_component<Rigid_Body_3D_Component>("rigid_body");
    floor_rigid_body3->set_type(Rigid_Body_3D_Component::Type::Static);

    std::shared_ptr<Box_3D_Shape> floor_shape3 = std::make_shared<Box_3D_Shape>();
    floor_shape3->dimension = Vector3f(12.5f, 0.5f, 6.0f);

    floor_rigid_body3->set_mass(0.f);
    floor_rigid_body3->create_shape(floor_shape3);

    scene.add_entity(floor3);


    // ---------------------- Wall1 ----------------------

    std::shared_ptr<Entity> wall1 = std::make_shared<Entity>("floor2");
    std::shared_ptr<Transform_Component> wall_transform1 = wall1->add_component<Transform_Component>("transform");
    wall_transform1->position = Vector3f(-8.f, 2.5f, 30.f);
    wall_transform1->scale = Vector3f(4.5f, 3.f, 0.1f);

    std::shared_ptr<Model_Component> wall_model1 = wall1->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");

    std::shared_ptr<Rigid_Body_3D_Component> wall_rigid_body1 = wall1->add_component<Rigid_Body_3D_Component>("rigid_body");
    wall_rigid_body1->set_type(Rigid_Body_3D_Component::Type::Static);

    std::shared_ptr<Box_3D_Shape> wall_shape1 = std::make_shared<Box_3D_Shape>();
    wall_shape1->dimension = Vector3f(5.0f, 15.f, 0.5f);

    wall_rigid_body1->set_mass(0.f);
    wall_rigid_body1->create_shape(wall_shape1);

    scene.add_entity(wall1);


    // ---------------------- Wall2 ----------------------

    std::shared_ptr<Entity> wall2 = std::make_shared<Entity>("wall2");
    std::shared_ptr<Transform_Component> wall_transform2 = wall2->add_component<Transform_Component>("transform");
    wall_transform2->position = Vector3f(8.f, 2.5f, 30.f);
    wall_transform2->scale = Vector3f(4.5f, 3.f, 0.1f);

    std::shared_ptr<Model_Component> wall_model2 = wall2->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");

    std::shared_ptr<Rigid_Body_3D_Component> wall_rigid_body2 = wall2->add_component<Rigid_Body_3D_Component>("rigid_body");
    wall_rigid_body2->set_type(Rigid_Body_3D_Component::Type::Static);

    std::shared_ptr<Box_3D_Shape> wall_shape2 = std::make_shared<Box_3D_Shape>();
    wall_shape2->dimension = Vector3f(5.0f, 15.f, 0.5f);

    wall_rigid_body2->set_mass(0.f);
    wall_rigid_body2->create_shape(wall_shape2);

    scene.add_entity(wall2);


    // ---------------------- Wall3 ----------------------

    std::shared_ptr<Entity> wall3 = std::make_shared<Entity>("wall2");
    std::shared_ptr<Transform_Component> wall_transform3 = wall3->add_component<Transform_Component>("transform");
    wall_transform3->position = Vector3f(0.f, 4.5f, 30.f);
    wall_transform3->scale = Vector3f(3.5f, 1.f, 0.1f);

    std::shared_ptr<Model_Component> wall_model3 = wall3->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");

    std::shared_ptr<Rigid_Body_3D_Component> wall_rigid_body3 = wall3->add_component<Rigid_Body_3D_Component>("rigid_body");
    wall_rigid_body3->set_type(Rigid_Body_3D_Component::Type::Static);

    std::shared_ptr<Box_3D_Shape> wall_shape3 = std::make_shared<Box_3D_Shape>();
    wall_shape3->dimension = Vector3f(5.0f, 1.5f, 0.5f);

    wall_rigid_body3->set_mass(0.f);
    wall_rigid_body3->create_shape(wall_shape3);

    scene.add_entity(wall3);


    // ---------------------- Door ----------------------

    std::shared_ptr<Entity> door = std::make_shared<Entity>("door");
    std::shared_ptr<Transform_Component> door_transform = door->add_component<Transform_Component>("transform");
    door_transform->position = Vector3f(0.f, 1.5f, 30.f);
    door_transform->scale = Vector3f(3.5f, 2.f, 0.1f);

    std::shared_ptr<Model_Component> door_model = door->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");
    door_model->set_material_color(Vector3f(0, 1, 0));

    std::shared_ptr<Rigid_Body_3D_Component> door_rigid_body = door->add_component<Rigid_Body_3D_Component>("rigid_body");
    door_rigid_body->set_type(Rigid_Body_3D_Component::Type::Dynamic);

    std::shared_ptr<Box_3D_Shape> door_shape = std::make_shared<Box_3D_Shape>();
    door_shape->dimension = Vector3f(4.25f, 1.0f, 0.2f);
    door_shape->mass = 20.f;

    door_rigid_body->set_mass(20.f);
    door_rigid_body->create_shape(door_shape);

    std::shared_ptr<Hinge_Constraint_3D_Component> hinge_constraint_door = door->add_component<Hinge_Constraint_3D_Component>("constraint");
    hinge_constraint_door->create_constraint(door_rigid_body, Vector3f(4.0f, 0.5f, 0.1f), Vector3f(0.f, 1.f, 0.f));
    hinge_constraint_door->set_limits_radians(0.f, 0.f);
    scene.add_entity(door);


    // ---------------------- Key ----------------------

    std::shared_ptr<Entity> key = std::make_shared<Entity>("key");
    std::shared_ptr<Transform_Component> key_transform = key->add_component<Transform_Component>("transform");
    key_transform->position = Vector3f(8.f, 0.5f, 25.f);
    key_transform->scale = Vector3f(.05f, 0.05f, 0.05f);

    std::shared_ptr<Model_Component> key_model = key->add_component<Model_Component>("model", "../../../assets/1/standar/utah-teapot.obj");
    key_model->set_material_color(Vector3f(1, 1, 0));

    std::shared_ptr<Rigid_Body_3D_Component> key_rigid_body = key->add_component<Rigid_Body_3D_Component>("trigger");
    key_rigid_body->set_type(Rigid_Body_3D_Component::Type::Trigger);

    std::shared_ptr<Box_3D_Shape> key_shape = std::make_shared<Box_3D_Shape>();
    key_shape->dimension = Vector3f(1.0f, 1.0f, 1.0f);
    key_rigid_body->create_shape(key_shape);

    std::shared_ptr<Key_Controller> key_controller = key->add_component<Key_Controller>("key_controller");
    key_controller->start(key_model, hinge_constraint_door);

    scene.add_entity(key);


    // ---------------------- Block1 ----------------------

    std::shared_ptr<Entity> block1 = std::make_shared<Entity>("block1");
    std::shared_ptr<Transform_Component> block_transform1 = block1->add_component<Transform_Component>("transform");
    block_transform1->position = Vector3f(0.f, 1.5f, 60.f);
    block_transform1->scale = Vector3f(0.5f, 2.f, 0.5f);

    std::shared_ptr<Model_Component> block_model1 = block1->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");
    block_model1->set_material_color(Vector3f(0, 0, 1));

    std::shared_ptr<Rigid_Body_3D_Component> block_rigid_body1 = block1->add_component<Rigid_Body_3D_Component>("rigid_body");
    block_rigid_body1->set_type(Rigid_Body_3D_Component::Type::Dynamic);

    std::shared_ptr<Box_3D_Shape> block_shape1 = std::make_shared<Box_3D_Shape>();
    block_shape1->dimension = Vector3f(0.5f, 2.0f, 0.5f);
    block_shape1->mass = 10.f;

    block_rigid_body1->set_mass(10.f);
    block_rigid_body1->create_shape(block_shape1);


    std::shared_ptr<Block_Controller> block_controller1 = block1->add_component<Block_Controller>("block_controller");

    scene.add_entity(block1);


    // ---------------------- Block2 ----------------------

    std::shared_ptr<Entity> block2 = std::make_shared<Entity>("block2");
    std::shared_ptr<Transform_Component> block_transform2 = block2->add_component<Transform_Component>("transform");
    block_transform2->position = Vector3f(-8.f, 1.5f, 60.f);
    block_transform2->scale = Vector3f(0.5f, 2.f, 0.5f);

    std::shared_ptr<Model_Component> block_model2 = block2->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");
    block_model2->set_material_color(Vector3f(0, 0, 1));

    std::shared_ptr<Rigid_Body_3D_Component> block_rigid_body2 = block2->add_component<Rigid_Body_3D_Component>("rigid_body");
    block_rigid_body2->set_type(Rigid_Body_3D_Component::Type::Dynamic);

    std::shared_ptr<Box_3D_Shape> block_shape2 = std::make_shared<Box_3D_Shape>();
    block_shape2->dimension = Vector3f(0.5f, 2.0f, 0.5f);
    block_shape2->mass = 10.f;

    block_rigid_body2->set_mass(10.f);
    block_rigid_body2->create_shape(block_shape2);

    std::shared_ptr<Block_Controller> block_controller2 = block2->add_component<Block_Controller>("block_controller");

    scene.add_entity(block2);


    // ---------------------- Block3 ----------------------

    std::shared_ptr<Entity> block3 = std::make_shared<Entity>("block3");
    std::shared_ptr<Transform_Component> block_transform3 = block3->add_component<Transform_Component>("transform");
    block_transform3->position = Vector3f(8.f, 1.5f, 60.f);
    block_transform3->scale = Vector3f(0.5f, 2.f, 0.5f);

    std::shared_ptr<Model_Component> block_model3 = block3->add_component<Model_Component>("model", "../../../assets/1/standar/cube.obj");
    block_model3->set_material_color(Vector3f(0, 0, 1));

    std::shared_ptr<Rigid_Body_3D_Component> block_rigid_body3 = block3->add_component<Rigid_Body_3D_Component>("rigid_body");
    block_rigid_body3->set_type(Rigid_Body_3D_Component::Type::Dynamic);

    std::shared_ptr<Box_3D_Shape> block_shape3 = std::make_shared<Box_3D_Shape>();
    block_shape3->dimension = Vector3f(0.5f, 2.0f, 0.5f);
    block_shape3->mass = 10.f;

    block_rigid_body3->set_mass(10.f);
    block_rigid_body3->create_shape(block_shape3);

    std::shared_ptr<Block_Controller> block_controller3 = block3->add_component<Block_Controller>("block_controller");

    scene.add_entity(block3);


    // ---------------------- Emitter ----------------------

    Emitter_Update emitter_update = [&](std::shared_ptr<Particle> particle, float deltaTime)
    {
        particle->lifespan -= deltaTime;
        particle->transform_component->position.y += 5 * deltaTime;

        particle->transform_component->scale.x = 0.2f - (particle->lifespan / 1.0f) * 0.2f;
        particle->transform_component->scale.y = 0.2f - (particle->lifespan / 1.0f) * 0.2f;
    };


    // ---------------------- Particles1 ----------------------

    std::shared_ptr<Entity> particles1 = std::make_shared<Entity>("particles");
    std::shared_ptr<Transform_Component> particles_transform1 = particles1->add_component<Transform_Component>("transform");
    particles_transform1->position = Vector3f(-8.0f, 2.0f, 60.f);
    particles_transform1->set_rotation_degrees(Vector3f(0.0f, 180.0f, 0.0f));

    Particle_Properties emitter_properties1;

    emitter_properties1.start_position = particles_transform1->get_position();
    emitter_properties1.start_rotation = particles_transform1->get_rotation();
    emitter_properties1.start_scale = Vector3f(0.0f, 0.0f, 1.0f);
                      
    emitter_properties1.lifespan = 0.85f;
    emitter_properties1.spawn_frecuency = 0.1f;
    emitter_properties1.size = 20;

    std::shared_ptr<Emitter> particles_controller1 = particles1->add_component<Emitter>("emitter", emitter_properties1, emitter_update);

    scene.add_entity(particles1);


    // ---------------------- Particles2 ----------------------

    std::shared_ptr<Entity> particles2 = std::make_shared<Entity>("particles");
    std::shared_ptr<Transform_Component> particles_transform2 = particles2->add_component<Transform_Component>("transform");
    particles_transform2->position = Vector3f(8.0f, 2.0f, 60.f);
    particles_transform2->set_rotation_degrees(Vector3f(0.0f, 180.0f, 0.0f));

    Particle_Properties emitter_properties2;

    emitter_properties2.start_position = particles_transform2->get_position();
    emitter_properties2.start_rotation = particles_transform2->get_rotation();
    emitter_properties2.start_scale = Vector3f(0.0f, 0.0f, 1.0f);
                      
    emitter_properties2.lifespan = 0.85f;
    emitter_properties2.spawn_frecuency = 0.1f;
    emitter_properties2.size = 20;

    std::shared_ptr<Emitter> particles_controller2 = particles2->add_component<Emitter>("emitter", emitter_properties2, emitter_update);

    scene.add_entity(particles2);


    // ---------------------- Finish ----------------------
    std::shared_ptr<Entity> finish = std::make_shared<Entity>("particles");
    std::shared_ptr<Finish_3D_Scene> finish_controller = finish->add_component<Finish_3D_Scene>("finish_controller");
    finish_controller->start({ block_controller1, block_controller2, block_controller3 }, { particles_controller1, particles_controller2 });


    // ---------------------- Light ----------------------

    std::shared_ptr<Entity> light = std::make_shared<Entity>("light");
    std::shared_ptr<Transform_Component>light_transform = light->add_component<Transform_Component>("transform");
    light_transform->position = Vector3f(10.f, 10.f, 10.f);

    std::shared_ptr<Light_Component>light_component = light->add_component<Light_Component>("light");
    scene.add_entity(light);
}


int main(int argc, char** argv)
{
    // ----------------------   Window   ----------------------

    Window window("Game", 800, 600, false);
    window.enable_vsync();


    // ---------------------- Load Scene ----------------------

    Scene scene(&window);
    Scene::scene = &scene;
    configure3(scene);
 

    // ----------------------     Run    ----------------------

	scene.run();


    return 0;
}
