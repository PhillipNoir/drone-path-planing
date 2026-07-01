# DronePathFinder: L-System Trajectory Engine

![C++](https://img.shields.io/badge/C++-23-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.14+-green.svg)
![Linux](https://img.shields.io/badge/OS-Linux-orange.svg)
![Google Test](https://img.shields.io/badge/Google_Test-Latest-orange.svg)
![Python](https://img.shields.io/badge/Python-3.10+-yellow.svg)
![Matplotlib](https://img.shields.io/badge/Matplotlib-Neon-blue.svg)

A high-performance C++23 engine designed to generate, simulate, and validate autonomous drone flight paths on a restricted 2D grid. This project leverages Lindenmayer Systems (L-Systems) for trajectory generation, Turtle Graphics for geometric translation, and a Backtracking DFS engine to ensure strict constraint compliance.

## Overview

The core objective of this engine is to compute complex, deterministic coverage routes for a drone operating within a strict 100x100 spatial boundary. The path is dictated by a formal grammar (L-System) executed over multiple iterations. Because mathematical string expansion can easily generate chaotic or out-of-bounds physical movements, the engine employs a safety validator to dynamically prune invalid instructions. 

**Strict Operational Constraints:**
1. The drone must strictly remain within the 100x100 coordinate grid.
2. No physical line segment can be traversed more than twice, preventing infinite loops and ensuring efficient area coverage.

## Theoretical Framework

### The Geometry of Formal Grammar
Standard string matching algorithms evaluate 1D data arrays. In this engine, 1D strings are mapped into 2D continuous Euclidean space. Because the drone executes 45° and 90° rotations, the coordinate system operates entirely in floating-point mathematics. 

### Defeating Floating-Point Inaccuracies
To enforce the constraint that "no segment is traversed more than twice," the engine must compare floating-point coordinates. Standard computer architecture introduces microscopic precision errors during trigonometric operations (sine/cosine). 
This engine solves the spatial memory problem by implementing a custom **Symmetric Segment Hash**. It truncates mathematical noise, rounding to 3 decimal places, and uses a bitwise XOR and commutative addition strategy. This guarantees that plotting a vector from Point A to Point B produces the exact same $O(1)$ memory address as returning from Point B to Point A.

## Subsystems Implemented

1. **L-System Generator (Formal Grammar Engine)**
   - Utilizes `std::unordered_map` for lightning-fast production rule lookups.
   - Generates massive command strings (A, B, C, D, E, F) through iterative rewriting, leveraging C++23 memory move semantics and pre-allocation to prevent heap fragmentation.

2. **Trigonometric Turtle Simulator (The Muscle)**
   - Acts as the physical translation layer. It parses the L-System strings and applies unit-circle trigonometry to move the drone.
   - It maintains a localized state (X, Y, Angle) and a chronological memory of every drawn segment.

3. **Backtracking DFS Validator (The Brain)**
   - A recursive Depth-First Search algorithm that explores the timeline of the L-System command string.
   - **State-Cloning:** Exploits C++ pass-by-value mechanics to create isolated, temporary universes (backups) of the drone's state. If an attempted movement violates grid boundaries or the revisit constraints, the timeline branch is instantly pruned, and the engine rolls back to the last valid state without complex undo logic.

## Architecture & Technologies

Structured with enterprise-level C++ conventions, separating logic, mathematical translation, and testing into a cohesive monolithic test suite.

- **C++23:** Leveraging `[[nodiscard]]`, `std::format`, and optimized standard library containers.
- **GoogleTest:** Handles the integrated algorithmic and performance benchmarking to evaluate three distinct routing strategies (Orthogonal, Angular, and Hybrid) in a single execution.
- **Python Data Visualization:** A decoupled script utilizing `pandas` and `matplotlib` to parse the C++ engine's raw CSV output into high-resolution, cyberpunk-styled neon path maps.

## Build & Visualization Instructions

Ensure you have a modern C++ compiler (GCC 13+ recommended), CMake, and Python 3 installed.

### 1. Compile the C++ Engine
Create an out-of-source build environment:
```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
```

### 2. Run the Benchmarks & Route Computation

Execute the monolithic Google Test binary. This will compute the routes, validate the physics, measure the microsecond performance, and export the valid coordinates to CSV files.

```bash
./run_tests
```

### 3. Visualize Results
Return to the project root and set up the Python environment to render the results.

```bash
cd ..
python3 -m venv venv
source venv/bin/activate
pip install pandas matplotlib

python3 scripts/plot_paths.py
```

The resulting high-resolution image (drone_paths_neon.png) will be saved in the build/ directory.

## Author

Sergio "Phillip Noir" Gonzalez -- Computer Engineering student and video game developer. This architecture was built as a capstone algorithmic design project at Universidad Autónoma Metropolitana (UAM). If it has helped you, please consider giving it a star!