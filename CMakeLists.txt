# Root/CMakeLists.txt
cmake_minimum_required(VERSION 3.10)

# Nome della soluzione
project(MyGraphicsEngine VERSION 0.1)

# Imposta lo standard C++ (C++14 o C++17 come preferisci)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Aggiungi le sottocartelle
add_subdirectory(engine)
add_subdirectory(client)