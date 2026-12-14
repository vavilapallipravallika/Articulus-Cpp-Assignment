# Testing Report – Articulus C++ Assignment

## 1. Development Environment
- **IDE:** Visual Studio 2026
- **Programming Language:** C++
- **Graphics Libraries:** OpenGL and GLUT
- **Platform:** Windows

## 2. Problem 1 – Circle Rasterization

| Test Case | Expected Result | Actual Result | Status |
|---|---|---|---|
| Application startup | 20 × 20 grid appears | Grid displayed successfully | Pass |
| Circle dragging | Circle radius updates while dragging | Circle interaction works successfully | Pass |
| Circle rasterization | Representative grid points turn blue | Selected points displayed in blue | Pass |
| Original circle | Thick blue circle appears | Thick blue circle displayed successfully | Pass |
| Inner and outer circles | Thin red circles appear | Both red circles displayed successfully | Pass |
| New circle reset | Previous circle and selection disappear | Previous circle disappears when a new circle is drawn | Pass |

## 3. Problem 2 – Best-Fit Circle

| Test Case | Expected Result | Actual Result | Status |
|---|---|---|---|
| Grid display | 20 × 20 grid appears | Grid displayed successfully | Pass |
| Point selection | Selected points turn blue | Points can be selected and deselected successfully | Pass |
| Best-fit calculation | Pressing G displays a fitted circle | Best-fit circle displayed successfully | Pass |
| Clear operation | Pressing C resets the grid | All selected points turn gray and the fitted circle disappears | Pass |

## 4. Conclusion

Both mandatory problems, Circle Rasterization and Best-Fit Circle, have been implemented and their main functionalities have been tested successfully.

The application successfully supports circle drawing, grid-point rasterization, best-fit circle calculation, point selection and deselection, and reset operations.

The project was developed using C++, OpenGL, GLUT and Visual Studio 2026.
