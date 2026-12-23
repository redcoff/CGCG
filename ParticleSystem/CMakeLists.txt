cmake_minimum_required(VERSION 3.10)
if(POLICY CMP0072)
    cmake_policy(SET CMP0072 NEW)
endif()
project(ParticleSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(particles
    OpenGL/src/Application.cpp
    OpenGL/src/Camera.cpp
    OpenGL/src/ParticleSystem.cpp
    OpenGL/src/Random.cpp
    OpenGL/src/Utils.cpp)
target_include_directories(particles PRIVATE Dependencies/glm)
target_link_libraries(particles PRIVATE GLEW::GLEW glfw OpenGL::GL)

# Shaders are loaded relative to the working directory
add_custom_command(TARGET particles POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/OpenGL/res $<TARGET_FILE_DIR:particles>/res)
