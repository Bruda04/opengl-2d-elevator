# OpenGL 2D Elevator Simulation

This project, **OpenGL 2D Elevator Simulation**, is a graphical application developed using OpenGL to simulate the behavior of an elevator in a 2D environment. It serves as both a learning tool for OpenGL graphics programming and as a simple demonstration of real-world elevator mechanics in a virtual setting.

## Features

- **Elevator Simulation**: Functional elevator that moves between floors with open and close door animations.
- **Interactive Controls**: Simulate floor requests and elevator movement through user inputs including mouse and keyboard interactions.
- **Realistic Behavior**: The elevator resumes idle state, responds to requests, and animates doors appropriately.
- **Stick Figure Interaction**: A "Stickman" character that can move left, right, and interact with the elevator.
- **Graphics**: Utilizes 2D rendering techniques to draw the elevator, stickman, and environment.
- **Physics**: Smooth movement and restrictions for elevator/floor interaction, including boundaries.

## Technologies Used

- **OpenGL**: For rendering 2D graphics.
- **C++**: Core language for the simulation and logic implementation.
- **GLFW**: For handling user inputs and creating rendering contexts.
- **Custom Rendering**: Built-in shape rendering, and texturing for UI and scene components.

## Getting Started

### Prerequisites

To run the simulation, you will need:
- A C++ compiler with C++17 support. (e.g., GCC, MSVC, Clang)
- OpenGL development libraries installed on your system.
- GLFW pre-installed for windowing.

### Compilation & Execution

1. Clone the repository:
   ```
   git clone https://github.com/Bruda04/opengl-2d-elevator.git
   cd opengl-2d-elevator
   ```

2. Use the provided `2DElevator.vcxproj` (Visual Studio project) or set up your own build environment pointing to the required dependencies.

3. Build the project.

4. Run the compiled binary to start the elevator simulation.

## How It Works

- The application keeps track of **elevator state**, **floor queues**, and **stickman position** to update the simulation every frame at the target 75 FPS.
- States include **Idle**, **Moving Up**, **Moving Down**, **Door Opening**, **Door Open**, and **Door Closing**.
- OpenGL is used to render the elevator cabin, doors, and characters dynamically as positions and states change.

## Author

This project was developed and is maintained by:

**Bruda04**
- GitHub: [Bruda04](https://github.com/Bruda04)
