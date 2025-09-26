cmake_minimum_required(VERSION 3.10)
project(Confini)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Confini src/Confini.cpp)

target_include_directories(Confini PUBLIC
    "${PROJECT_SOURCE_DIR}/include"
)

add_executable(main_app app/main.cpp)

target_link_libraries(main_app PRIVATE Confini)


