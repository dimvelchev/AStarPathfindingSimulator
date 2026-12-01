# A* Pathfinding & Navigation Simulator

An interactive desktop application built with **C++17** and **SFML 3.1** that visualizes how the **A\*** pathfinding algorithm finds a shortest-cost route through a grid with obstacles.

The simulator lets you edit the map, select a heuristic, and watch A* expand nodes before drawing the final route.

## Features

- **Interactive 20 x 25 grid**: place or erase walls and choose start/goal positions.
- **Three heuristics**: Manhattan, Euclidean, and Octile.
- **4-direction movement** with Manhattan and Euclidean; **8-direction movement** with Octile.
- **Diagonal movement cost** of `sqrt(2)` and corner-cutting prevention.
- **Animated search**: explored nodes appear in blue, followed by the shortest-cost path in yellow.
- **Pause / Resume / Replay** controls and a progress indicator.
- **Search statistics**: steps, total path cost, explored nodes, execution time, and selected heuristic.
- **Dark-themed graphical interface** with an always-visible control panel.

## Technologies

- C++17
- SFML 3.1
- C++ Standard Library (`std::vector`, `std::map`, `std::priority_queue`)
- Visual Studio 2022 (Windows, x64)

## How A* Works

A* selects candidates using:

```text
f(n) = g(n) + h(n)
```

- `g(n)` is the best known cost from the starting cell to the current cell.
- `h(n)` estimates the remaining distance to the destination.
- `f(n)` is the search priority.

| Heuristic | Formula | Movement in this application |
| --- | --- | --- |
| Manhattan | `abs(dx) + abs(dy)` | 4 directions |
| Euclidean | `sqrt(dx*dx + dy*dy)` | 4 directions |
| Octile | `max(dx,dy) + (sqrt(2)-1)*min(dx,dy)` | 8 directions |

**Note:** Choosing Octile also enables diagonal movement. Therefore, differences between Octile and the other modes reflect both the heuristic and the movement rules, not just the heuristic alone.

## Controls

| Input | Action |
| --- | --- |
| Left click / drag | Use the selected editing tool |
| Right click / drag | Remove walls |
| `1`, `2`, `3` | Select Walls, Start, or Goal |
| `M`, `E`, `O` | Select Manhattan, Euclidean, or Octile |
| `Enter` or `Space` | Start the search |
| `P` | Pause / resume animation |
| `R` | Replay animation |
| `C` | Clear all walls |
| `Esc` | Close the application |

The same main actions can also be accessed using the buttons in the control panel.

## Build and Run (Visual Studio 2022)

The project currently uses a **Visual Studio solution** rather than CMake.

1. Install Visual Studio 2022 with **Desktop development with C++**.
2. Download and extract [SFML 3.1 for Visual Studio 2022, x64](https://www.sfml-dev.org/download/sfml/3.1.0/).
3. Open `AStarPathfindingSimulator.sln` in Visual Studio.
4. Select **Debug | x64** and enable **C++17** or newer under **Project Properties > C/C++ > Language**.
5. Set **C/C++ > General > Additional Include Directories** to the local SFML `include` directory.
6. Set **Linker > General > Additional Library Directories** to the local SFML `lib` directory.
7. Under **Linker > Input > Additional Dependencies**, add:

   ```text
   sfml-graphics-d.lib
   sfml-window-d.lib
   sfml-system-d.lib
   ```

8. Copy these files from SFML's `bin` folder next to the generated `.exe` (typically `x64/Debug`):

   ```text
   sfml-graphics-d-3.dll
   sfml-window-d-3.dll
   sfml-system-d-3.dll
   ```

9. Build with **Ctrl + Shift + B** and run with **Ctrl + F5**.

For **Release**, use the corresponding `.lib` and `.dll` files **without `-d`**. Local SFML installation paths may need updating in Project Properties after cloning the repository.

## Project Structure

```text
AStarPathfindingSimulator.sln
AStarPathfindingSimulator/
  AStarPathfindingSimulator.cpp   # SFML interface and animation
  AStar.cpp / AStar.h             # A* and heuristics
  Grid.cpp / Grid.h               # Grid and neighboring cells
  Position.h                      # Grid coordinates
README.md
.gitignore
```

*The exact solution folder layout may vary.*

## Additional Notes

- The search is computed first, and its exploration history is then replayed visually.
- Search execution time measures the algorithm, **not** the animation duration.
- The application uses a font installed with Windows.
- SFML is an external dependency and is not included in this repository.
