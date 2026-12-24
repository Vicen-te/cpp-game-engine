# cpp-game-engine — a component-based C++20 game engine (OpenGL / SDL2 / Box2D / Bullet)

A small game engine written from scratch in modern C++ during my Video Game Design and
Development degree (ESNE, 2023–2024), plus three playable demos built on top of it.
About 12,000 lines of my own code across the engine and the demos.

<p align="center">
  <img src="docs/demo_3d_collect.png" width="32%" alt="Demo 1: third-person collect-the-numbers arena with the engine's own colliders">
  <img src="docs/demo_2d_contraption.png" width="32%" alt="Demo 2: Box2D contraption with dispensers, lifts and particles">
  <img src="docs/demo_3d_tank.png" width="32%" alt="Demo 3: physics-driven tank with hinge/slider constraints (Bullet)">
</p>

## What it is

The engine is organised around a **task kernel** and an **entity–component** model:

| Layer | Responsibility | Where |
|---|---|---|
| **Kernel** | Priority-ordered task scheduler (sorted `std::vector` of `Task_Wrapper`), fixed per-frame execute/finalize cycle with a frame timer | `Engine/code/headers/Kernel.hpp`, `Task.hpp` |
| **Scene** | Owns the kernel and the entities; creates the tasks and routes components to them (physics bodies, emitters, renderables) | `Scene.hpp` |
| **Entity / Component** | `Entity` = a named map of `std::shared_ptr<Component>`; components are added by type and picked up by the matching task. Parent/child transforms | `Entity.hpp`, `Component.hpp`, `Transform_Component.hpp` |
| **Tasks** | `Input_Task`, `Control_Task`, `Physics_2D_Task`, `Physics_3D_Task`, `Collider_Task`, `Particle_Task`, `Render_Task` | `*_Task.hpp` |
| **Rendering** | SDL2 window + OpenGL context (`Window`); `Render_Task` maps `Model_Component`, `Light_Component` and `Camera_Component` onto the scene graph of Ángel Rodríguez's OpenGL toolkit (`glt::Render_Node`, `glt::Model_Obj`, see Credits) | `Window.cpp`, `Render_Task.cpp` |
| **Physics** | 2D with **Box2D 2.4.1** (box/circle/edge/chain/polygon shapes, revolute joints, contact listener) and 3D with **Bullet 3.17** (rigid bodies, triggers, hinge / slider / generic constraints, a `Vehicle_3D_Component` for the tank) | `Rigid_Body_*`, `*_Constraint_*`, `Contact_Listener_*` |
| **Messaging** | `Message_Dispatcher` / `Message_Listener` and an `Event` / `Event_Receiver` pair, so game controllers react to collisions and input without coupling | `Message*.hpp`, `Event*.hpp` |
| **Particles** | Pooled emitters (`Particle_Pool`, `Emitter`, `Particle_Properties`) updated by their own task | `Particle*.hpp` |
| **Audio** | `Music_Component` / `Sound_Component` on SDL2_mixer through an `Audio_Manager` | `Audio*.hpp` |

The **game layer** (`Game/code`) only contains controllers and scenes: `Tank_Controller`, `Cannon_Controller`,
`Car_Controller`, `Intelligent_Robot`, `Lift_Controller`, `Dispenser`, `Key_Controller`, … — each one a
`Control_Component` that talks to the engine through components and messages.

## The three demos

Selected at compile time in `Game/code/sources/main.cpp` (`configure1_1`, `configure2`, `configure3`):

1. **Collect the numbers** (left) — third-person arena (WASD + Shift, right-drag orbits the camera arm):
   pick up the five spinning numbers in order while a robot bounces around the walls; built on the engine's
   own `Cube_Collider` / `Collider_Task` (trigger and static volumes, before Bullet was integrated), with
   SDL2_mixer ambience and a warning sound on contact. An `Intelligent_Robot` variant that hunts the
   numbers itself is available in the same scene.
2. **2D contraption** (centre) — a Rube-Goldberg course on Box2D: car, dispensers dropping balls into funnels,
   lifts, a rotating T-platform, scene limits and a finish trigger; particles on impact.
3. **3D tank** (right) — a T-34 as a Bullet `Vehicle_3D_Component` with a cannon that fires rigid
   bodies at targets; hinge-constrained platforms, a slider-constrained lift, a key/finish trigger.

## Build

Windows / Visual Studio 2022 (C++20). All third-party libraries are vendored under `Engine/libraries/`
(Box2D, Bullet, SDL2, SDL2_mixer, the OpenGL toolkit), so no package manager is needed:

1. Open `Engine/projects/visual-studio-2022/Engine.sln` and build the static library.
2. Open `Game/projects/visual-studio-2022/Game.sln`, pick the demo in `main.cpp` and build **Debug | x64**
   (the vendored `opengl-toolkit-release.lib` predates `Material::set_color`, so Release does not link).
3. Run from a folder three levels below the repo root (e.g. `binaries/<build>/Build/`): assets and audio are
   loaded relative to it (`../../../assets`, `../../../audio`).

Pre-built demos are kept under `binaries/` (2D contraption: `2024_06_22`, 3D tank: `2024_06_23`).

## Tests

`Engine/tests` checks the kernel's task order. It needs CMake and a C++20 compiler, but no window, GPU or
third-party library:

```
cmake -S Engine/tests -B build/tests
cmake --build build/tests --config Debug
ctest --test-dir build/tests -C Debug --output-on-failure
```

## Credits

- **OpenGL toolkit** (`Engine/libraries/opengl-toolkit`) © Ángel Rodríguez Ballesteros — the scene-graph /
  OBJ-loading library he provides to his students at ESNE. The engine integrates it; it is not my code.
- Box2D (Erin Catto), Bullet Physics, SDL2 and SDL2_mixer, under their own licenses.
- Number models (`assets/1/number`): ["3D Number" series](https://skfb.ly/o8LZr) by Jihambru on Sketchfab,
  [CC BY 4.0](http://creativecommons.org/licenses/by/4.0/).
- Sounds (`audio/1`): *Throw Knife* (Anonymous) and *Rainforest Ambience* (GlorySunz) from soundbible.com,
  public domain.
- Utah teapot and Stanford bunny: the classic public reference meshes.
- T-34 model and textures (`assets/1/T-34`): third-party asset of unrecorded origin, used only for this
  university assignment and not covered by the MIT license; will be removed on request.

Everything else — kernel, scene, entity/component system, tasks, physics integration, messaging,
particles, audio, window/context handling and the three demos — is mine, MIT licensed.
