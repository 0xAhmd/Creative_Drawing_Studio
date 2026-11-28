# Creative Drawing Studio

A beginner-friendly 2D drawing application made with C++, OpenGL, and FreeGLUT for Computer Graphics Lab 03.

## Features

- Point drawing
- Freehand drawing with mouse dragging
- Straight lines
- Rectangle outlines
- Circles generated from vertices
- Filled convex polygons with a black outline
- Four drawing colors: red, green, blue, and yellow
- Clear-screen and exit commands
- Completed shapes are stored and redrawn, so earlier drawings remain visible
- On-screen toolbar with keyboard instructions

## Keyboard controls

| Key | Action |
|---|---|
| `1` | Point tool |
| `2` | Freehand tool |
| `3` | Line tool |
| `4` | Rectangle tool |
| `5` | Circle tool |
| `6` | Polygon tool |
| `R` | Red |
| `G` | Green |
| `B` | Blue |
| `Y` | Yellow |
| `C` | Clear the drawing board |
| `Enter` | Finish the polygon (after clicking at least 3 vertices) |
| `Esc` | Exit |

Use the left mouse button to click or drag, depending on the selected tool.

## Requirements

- A C++ compiler
- OpenGL and GLU development libraries
- FreeGLUT development library

## Build on Linux

On Debian/Ubuntu, install the dependencies:

```bash
sudo apt update
sudo apt install build-essential freeglut3-dev
```

Compile from this folder:

```bash
g++ main.cpp -o CreativeDrawingStudio -std=c++11 -lglut -lGLU -lGL
```

Run:

```bash
./CreativeDrawingStudio
```

## Build on Windows

Install FreeGLUT and configure your IDE's include and library directories. Link these libraries:

- `freeglut` (or `freeglut.lib`)
- `opengl32`
- `glu32`

Then build `main.cpp` as a C++ console application. The exact setup steps depend on your IDE and how FreeGLUT was installed.

## Project architecture

The program is kept in one source file and organized into small sections:

1. `Point`, `Tool`, and `Shape` define drawing data.
2. `convertCoordinates()` converts mouse coordinates to OpenGL coordinates.
3. `drawShape()` and `drawCircle()` render individual shapes.
4. `display()` redraws all saved shapes and the current preview.
5. `mouse()` and `motion()` handle mouse input.
6. `keyboard()` handles tool selection, colors, clear, polygon finish, and exit.
7. `initialize()` sets up the 2D projection.
8. `main()` creates the window and registers the GLUT callbacks.

## Notes

- The polygon tool is intended for convex polygons, as specified by the lab task.
- Drawings are kept in memory while the program is running; they are not saved to a file.
- The toolbar occupies the top 60 pixels of the window, so drawing starts below it.
