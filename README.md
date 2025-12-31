# ObjectViewer

A simple 3D mesh viewer built in C and C++ using SDL2.  
This project includes:

- `file_editor.cpp`: Converts a JS-like mesh file into a C/C++ header (`mesh_data.h`).  
- `main.c`: Renders the mesh using SDL2 with simple 3D transformations and projection.  

## Dependencies

- **SDL2** development libraries
- **CMake** 3.10 or newer
- Standard C/C++ compiler (`gcc` / `g++`)

mkdir build
cd build
cmake ..
cmake --build .
./file_editor
./main_exec

## Next additions
- accept .obj file types 
- fill triangles
- painters algorithm
- back culling
