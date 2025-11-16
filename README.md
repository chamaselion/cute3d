# cub3D CMake Build Instructions

## Standard Build

1. Configure the project:
   ```sh
   cmake -S . -B build
   ```
2. Build:
   ```sh
   cmake --build build
   ```
3. Run:
   ```sh
   ./build/cub3D
   ```

## Performance Build

1. Configure with performance flags:
   ```sh
   cmake -S . -B build -DPERFORMANCE_BUILD=ON
   ```
2. Build:
   ```sh
   cmake --build build
   ```
3. Run:
   ```sh
   ./build/cub3D
   ```

## Dependencies
- SDL2
- SDL2_image

Make sure SDL2 and SDL2_image development libraries are installed on your system.

---
This replaces the previous Makefile-based build system. Use CMake for all future builds.
