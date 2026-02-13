cmake_minimum_required(VERSION 3.21)

project(Trunf LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Path to raylib
set(RAYLIB_PATH "C:/raylib/raylib")

# Executable
# add_executable(Trunf
#     src/main.cpp
# )

file(GLOB_RECURSE TRUNF_SOURCES
     CONFIGURE_DEPENDS
     src/*.cpp)

add_executable(Trunf ${TRUNF_SOURCES})

# Include paths
target_include_directories(Trunf PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${RAYLIB_PATH}/src
)

# Library paths
target_link_directories(Trunf PRIVATE
    ${RAYLIB_PATH}/src
)

# Link libraries
target_link_libraries(Trunf
    raylib
    opengl32
    gdi32
    winmm
)

# add_custom_command(TARGET Trunf PRE_BUILD
#     COMMAND taskkill /F /IM Trunf.exe /T 2>nul || (exit 0)
#     COMMENT "Killing any running Trunf.exe instances"
# )