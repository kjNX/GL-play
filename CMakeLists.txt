cmake_minimum_required(VERSION 4.0)
project(GLfirst)

set(CMAKE_CXX_STANDARD 26)

find_package(OpenGL)
find_package(GLUT)
find_package(glfw3)

add_library(glad.o glad/glad.c glad/KHR/khrplatform.h glad/glad/glad.h)

add_executable(GLfirst main.cpp)
target_link_libraries(GLfirst OpenGL::GL GLUT::GLUT)

add_executable(GLsecond core.cpp)
target_link_libraries(GLsecond glfw glad.o)

add_executable(e1 e1.cpp)
target_link_libraries(e1 glfw glad.o)

add_executable(basic basic.cpp
        Shader.cpp
        Shader.hpp
        Program.cpp
        Program.hpp
        Vec2.hpp
        Vec3.hpp
        Generate.cpp
        Generate.hpp)
target_link_libraries(basic glfw glad.o)
add_executable(parabolic parabolic.cpp
        Shader.cpp
        Shader.hpp
        Program.cpp
        Program.hpp
        Vec2.hpp
        Vec3.hpp
        Generate.cpp
        Generate.hpp)

target_link_libraries(parabolic glfw glad.o)