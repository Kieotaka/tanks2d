cmake_minimum_required(VERSION 3.16)
project(Tanks2D CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(tanks2d
    src/main.cpp
    src/game/Tank.cpp
    src/game/Bullet.cpp
    src/game/TaskManager.cpp
    src/game/Match.cpp
    src/threads/PhysicsThread.cpp
    src/threads/AntiCheat.cpp
)

target_include_directories(tanks2d PRIVATE src)
target_link_libraries(tanks2d PRIVATE Threads::Threads)