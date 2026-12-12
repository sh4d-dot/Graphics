cmake_minimum_required(VERSION 3.20)
project(NeonDistrict LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics Window System)

add_executable(NeonDistrict src/main.cpp)
target_link_libraries(NeonDistrict PRIVATE SFML::Graphics SFML::Window SFML::System)
