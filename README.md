# Articulus – C++ Software Engineer Assignment

## Project Overview

This project implements two circle-related computer graphics problems using C++, OpenGL and GLUT.

### Development Environment
- IDE: Visual Studio 2026
- Programming Language: C++
- Graphics Library: OpenGL
- Window and Input Library: GLUT
- Platform: Windows

## Problem 1 – Circle Rasterization

### Description
This feature allows users to draw a circle using the mouse and highlights the grid points representing its circumference.

### Implementation
- Displays a 20 × 20 grid of gray points.
- Mouse-down establishes the circle center.
- Mouse dragging updates the circle radius.
- Mouse release rasterizes the circle by selecting representative grid points.
- Selected points are displayed in blue.
- Original circle is displayed as a thick blue circle.
- Inner and outer circles are displayed in red.
- Drawing a new circle resets the previous selection.

## Problem 2 – Best-Fit Circle

### Description
This feature calculates and displays a best-fit circle based on user-selected grid points.

### Implementation
- Displays a 20 × 20 grid.
- Clicking a point toggles its selection between gray and blue.
- Pressing `G` calculates and displays the best-fit circle.
- Pressing `C` clears the selected points and fitted circle.
- Uses algebraic least-squares circle fitting.
- Uses Gaussian elimination with partial pivoting to solve the system of equations.

## Controls

| Key / Action | Function |
|---|---|
| `1` | Switch to Circle Rasterization |
| `2` | Switch to Best-Fit Circle |
| Left mouse drag | Draw a circle in Problem 1 |
| Left mouse click | Select or deselect a point in Problem 2 |
| `G` | Generate the best-fit circle |
| `C` | Clear selected points and fitted circle |
| `ESC` | Exit the application |

## Build and Run Instructions

1. Open the Visual Studio solution file (`.sln`).
2. Select the appropriate build configuration.
3. Build the solution.
4. Run the application.
5. Select mode `1` or `2` to use the respective functionality.

Ensure the required OpenGL and GLUT dependencies are available.

## Project Structure

- `main.cpp` – Application entry point.
- `Canvas.h` – Base Canvas class declaration.
- `Canvas.cpp` – OpenGL/GLUT initialization and drawing utilities.
- `MyCanvas.h` – Custom Canvas class declaration.
- `MyCanvas.cpp` – Grid rendering, mouse interaction and circle algorithms.

## Optional Extra Credit

Best-Fit Ellipse is not implemented.

## Conclusion

Both mandatory problems, Circle Rasterization and Best-Fit Circle, have been implemented in the C++ application.
