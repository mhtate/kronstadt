# Application Requirements

## Overview
Interactive Qt5 application that visualizes ship geometry and calculates optimal viewing lines.

## Functional Requirements
1. Load ship point coordinates from text file
2. Load viewer configuration with positions and parameters
3. Visualize ship points as connected line segments
4. Display two viewer positions (forward and backward)
5. Calculate shortest viewing lines through ship points to sea
6. Provide interactive visualization with zoom/pan

## Technical Specifications
- Qt5 for GUI and graphics
- C++17 for core logic
- CMake build system
- Cross-platform compatibility

## Data Specifications
### Ship Points
- 2D coordinates in Cartesian system
- One point per line: "x y" format

### Viewer Configuration
- Forward viewer position (x_f, y_f)
- Aft viewer position (x_a, y_a)  
- Maximum edge distances for sea calculation

## Implementation Specific
- Using GrahamScan algorithm
- !Due to initial constraints and requirements, a workaround involving a negative window width was implemented. It is evident that this solution requires revision; however, it has been retained due to its historical significance within the project context.

## Installation
```
cd kronstadt
mkdir -p build
cd build
cmake -S .. -B .
cmake --build .
```

## Running
![Running the app](./images/running.gif)


