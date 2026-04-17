cmake_minimum_required(VERSION 3.20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(matvec2 LANGUAGES CXX)

add_library(matvec INTERFACE)
target_include_directories(matvec
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

install(TARGETS matvec)
install(FILES include/matvec.hpp DESTINATION include)
install(DIRECTORY include/matvec DESTINATION include)
