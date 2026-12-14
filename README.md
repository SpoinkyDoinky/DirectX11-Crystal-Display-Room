
# DirectX 11 – Interactive Crystal Display Room

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus)
![DirectX](https://img.shields.io/badge/Graphics%20API-DirectX%2011-107C10)
![HLSL](https://img.shields.io/badge/Shaders-HLSL-blueviolet)
![Windows](https://img.shields.io/badge/Platform-Windows-0078D6)
![Visual Studio](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91)

## Overview

The Interactive Crystal Display Room is a real-time 3D graphics application developed using C++, DirectX 11 and High-Level Shader Language (HLSL).

The application presents an interactive exhibition environment containing animated crystal displays, procedurally generated textures and configurable lighting. Users can freely navigate the environment and manipulate visual effects through keyboard and mouse input.

Unlike projects developed using conventional game engines, this application implements its rendering systems directly through the DirectX 11 graphics API, demonstrating an understanding of the underlying graphics pipeline, shader programming and real-time rendering techniques.

This project was developed as part of my Computer Science with Games Programming degree.

## Project Objectives

- Develop an interactive 3D application using DirectX 11.
- Implement a real-time rendering pipeline without relying on a game engine.
- Develop custom vertex and pixel shaders using HLSL.
- Implement first-person camera movement and interaction.
- Generate textures procedurally through code.
- Apply lighting, transformations and animation to 3D objects.
- Demonstrate an understanding of fundamental computer graphics principles.

## Key Features

### Real-Time 3D Rendering

The application implements a DirectX 11 rendering pipeline responsible for displaying and updating the 3D environment in real time.

Features include:

- Direct3D device and device context initialisation.
- Swap chain configuration.
- Vertex and index buffers.
- Depth buffering.
- Mesh rendering.
- World, view and projection transformations.
- Continuous rendering and update loops.

### Interactive 3D Environment

The scene consists of a purpose-built exhibition room containing multiple crystal displays and architectural elements.

- Textured floors and walls.
- Display plinths and decorative panels.
- Multiple crystal display objects.
- Animated crystal rotation.
- Interactive visual effects.
- Freely navigable 3D environment.

### Custom HLSL Shaders

Custom shaders control the visual appearance of objects within the scene.

The shader implementation incorporates:

- Vertex transformations.
- Pixel colour calculations.
- Texture sampling.
- Diffuse lighting.
- Time-dependent crystal pulse effects.
- Configurable visual properties.

Shader parameters can be modified during runtime, allowing users to interact with the scene's visual behaviour.

### Procedural Texture Generation

Textures are generated programmatically rather than relying entirely on externally created image assets.

This demonstrates:

- Programmatic texture creation.
- Pixel-level colour manipulation.
- Texture resource management.
- Integration of generated textures into the rendering pipeline.

### Lighting System

The application uses diffuse lighting to enhance the appearance of objects and provide greater visual depth within the environment.

Lighting intensity can be modified during runtime, allowing users to observe changes in the appearance of the scene.

### First-Person Camera

A dedicated camera system provides intuitive navigation throughout the display room.

- Keyboard-based movement.
- Mouse-controlled camera orientation.
- Real-time view matrix calculations.
- Independent camera position and rotation.
- First-person exploration.

### Runtime Interaction

Users can independently control several visual effects without restarting the application.

The application window title also displays the current states of the configurable effects.

## Controls

| Input | Action |
|---|---|
| W | Move forward |
| A | Move left |
| S | Move backwards |
| D | Move right |
| Mouse | Look around |
| Space | Toggle crystal pulse effect |
| R | Toggle crystal rotation |
| L | Toggle lighting intensity |

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core application development |
| DirectX 11 | Real-time graphics rendering |
| HLSL | Vertex and pixel shader development |
| Direct3D 11 | Graphics pipeline and resource management |
| DXGI | Swap chain and graphics infrastructure |
| DirectXMath | Vector and matrix mathematics |
| Win32 API | Windows application and input handling |
| Visual Studio | Development, compilation and debugging |
| Git | Version control |

## System Architecture

The application separates rendering, camera management and shader logic into dedicated components.

| Component | Responsibility |
|---|---|
| Application System | Application initialisation and execution |
| Rendering System | Graphics pipeline and scene rendering |
| Camera System | Movement, orientation and view transformations |
| Shader System | Vertex and pixel processing |
| Texture System | Procedural texture generation |
| Lighting System | Surface illumination and lighting intensity |
| Input System | Keyboard and mouse interactions |
| Animation System | Crystal rotation and pulse effects |

## Core Project Files

| File | Responsibility |
|---|---|
| `DXApp.h` | Core application declarations |
| `DXApp.cpp` | DirectX initialisation, rendering and scene management |
| `Camera.h` | Camera class declarations |
| `Camera.cpp` | Camera movement, orientation and transformations |
| `Shaders/ColourShader.hlsl` | Custom vertex and pixel shader implementation |

## Rendering Pipeline

The application follows the programmable DirectX 11 graphics pipeline:

1. Process user input.
2. Update camera position and orientation.
3. Update object transformations and animations.
4. Prepare vertex and index buffers.
5. Supply transformation and lighting data to shaders.
6. Execute vertex shader processing.
7. Rasterise scene geometry.
8. Execute pixel shader processing.
9. Apply depth testing.
10. Present the rendered frame.

This process repeats throughout the application's execution to produce an interactive real-time environment.

## Technical Skills Demonstrated

### Software Development

- Object-oriented C++ programming.
- Modular software architecture.
- Windows application development.
- Graphics resource management.
- Runtime input handling.
- Software debugging and problem-solving.

### Graphics Programming

- DirectX 11 graphics API implementation.
- Programmable graphics pipelines.
- Vertex and pixel shader development.
- Vertex and index buffer management.
- Procedural texture generation.
- Real-time lighting calculations.
- Depth buffering.
- 3D mesh rendering.

### Mathematics

- Vector mathematics.
- Matrix transformations.
- Three-dimensional coordinate systems.
- World, view and projection matrices.
- Camera orientation calculations.
- Time-dependent animation.

## Getting Started

### Prerequisites

- Windows operating system.
- Visual Studio with Desktop Development with C++ installed.
- Windows SDK.
- DirectX 11-compatible graphics hardware.
- C++17 support.

The project does not require an external game engine or DirectX Tool Kit.

### Installation

Clone the repository:

```bash
git clone https://github.com/SpoinkyDoinky/DirectX11-Crystal-Display-Room.git
```

Then:

1. Open the project in Visual Studio.
2. Select the x64 build configuration.
3. Ensure the required Windows SDK is installed.
4. Build the solution.
5. Launch the application.

### Required Libraries

The application uses the following DirectX libraries:

```text
d3d11.lib
dxgi.lib
d3dcompiler.lib
```

### Shader Configuration

The application loads its HLSL shader from:

```text
Shaders/ColourShader.hlsl
```

If the application encounters an issue locating its shader file, ensure the Visual Studio debugging working directory is configured as:

```text
$(ProjectDir)
```

## Current Limitations

The application is designed as a demonstration of fundamental graphics programming techniques rather than a production-ready rendering engine.

- Geometry is primarily constructed from primitive meshes.
- Lighting is based on a simplified diffuse lighting model.
- The application targets Windows and DirectX 11-compatible hardware.
- Advanced rendering effects are outside the current project scope.

## Future Development

Potential extensions to the project include:

- Physically based rendering (PBR).
- Specular lighting and reflections.
- Dynamic shadow mapping.
- Bloom and emissive post-processing.
- Transparent and refractive crystal materials.
- External 3D model loading.
- Multiple dynamic light sources.
- Instanced rendering.
- Graphics performance profiling.
- Expanded scene management architecture.

## Academic Context

This project was developed as part of my undergraduate Computer Science with Games Programming degree.

The project focuses on understanding the underlying technologies responsible for real-time 3D rendering, implementing graphics systems directly rather than relying on the abstractions provided by existing game engines.

It combines practical software development, mathematical principles and graphics programming to produce a functional interactive 3D application.

## Author

**Jak Wilkinson**

Computer Science with Games Programming

Developed as an undergraduate graphics programming project.
