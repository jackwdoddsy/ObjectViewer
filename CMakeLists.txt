cmake_minimum_required(VERSION 3.10)
project(ObjectViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

# SDL2
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

# Source directory
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# -----------------------------
# file_editor executable
# -----------------------------
add_executable(file_editor
    ${SRC_DIR}/file_editor.cpp
)
target_link_libraries(file_editor ${SDL2_LIBRARIES})

# Add a custom target to run file_editor after building
add_custom_target(run_file_editor
    COMMAND file_editor
    DEPENDS file_editor
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

# -----------------------------
# main executable
# -----------------------------
add_executable(main_exec
    ${SRC_DIR}/main.c
)
target_link_libraries(main_exec ${SDL2_LIBRARIES} m) # link math library for C

# Add a custom target to run main_exec after building
add_custom_target(run_main
    COMMAND main_exec
    DEPENDS main_exec
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
