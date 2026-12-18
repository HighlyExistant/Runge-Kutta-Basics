cmake_minimum_required(VERSION 3.24)
set(CMAKE_CXX_STANDARD 17)
project(runge_kutta)

file(MAKE_DIRECTORY "include")
file(GLOB_RECURSE CPPSources RELATIVE ${CMAKE_SOURCE_DIR} "src/*.cpp")
file(GLOB_RECURSE LIBSources RELATIVE ${CMAKE_SOURCE_DIR} "lib/*.lib" "lib/*.dll")
file(GLOB_RECURSE INCLUDESources RELATIVE ${CMAKE_SOURCE_DIR} "include/*.hpp")

add_subdirectory(matplotplusplus)

add_executable(${PROJECT_NAME} ${CPPSources} ${INCLUDESources})
include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/include/")
target_link_libraries(${PROJECT_NAME} PUBLIC matplot)
