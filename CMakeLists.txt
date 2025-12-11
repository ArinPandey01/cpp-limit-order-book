cmake_minimum_required(VERSION 3.10)

project(order-book)

include_directories(include)

add_executable(simulate src/simulation/main.cpp src/engine/engine.cpp)
