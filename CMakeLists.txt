cmake_minimum_required(VERSION 3.16)
project(loja_jogos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(loja_jogos src/main.cpp)
target_include_directories(loja_jogos PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)