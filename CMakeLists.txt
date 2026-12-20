# Autore: Daniele Musolino

# Versione minima di c++
cmake_minimum_required(VERSION 3.10)
project(gradient_descent LANGUAGES CXX)

# Standard C++11 come da consegna
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Serve avere librerie esterne OpenGL e glfw3 per eseguire
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)

# Cartelle dove cercare gli header (tutti i .h e exprtk.hpp)
include_directories(include extern/include)

# File sorgente (.cpp) da compilare insieme
add_executable(gradient_descent
    src/main.cpp
    src/expr_function.cpp
    src/gradient_descent.cpp
    src/user_input.cpp
    src/surface_mesh.cpp
    src/viewer.cpp
)

# Come da indicazioni usiamo -O2 per ottimizzare velocita' e i soliti flag per il controllo
target_compile_options(gradient_descent PRIVATE -O2 -Wall -Wextra)

# Colleghiamo le librerie grafiche all'eseguibile
target_link_libraries(gradient_descent PRIVATE glfw OpenGL::GL)