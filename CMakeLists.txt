cmake_minimum_required(VERSION 3.16)
project(loja_jogos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(loja_nucleo
    src/produto.cpp
    src/jogo.cpp
    src/dlc.cpp
    src/assinatura.cpp
    src/biblioteca.cpp
)

target_include_directories(loja_nucleo PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(loja_nucleo PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wold-style-cast
    -Wcast-align
    -Wconversion
    -Wsign-conversion
    -Wnon-virtual-dtor
    -Wdouble-promotion
    -Wformat=2
    -Werror
)

add_executable(loja_jogos src/main.cpp)
target_link_libraries(loja_jogos PRIVATE loja_nucleo)