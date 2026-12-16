cmake_minimum_required(VERSION 3.16)
project(loja_jogos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(COM_GUI "Compilar a interface grafica em Qt 6" ON)

set(LOJA_AVISOS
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

add_library(loja_nucleo
    src/produto.cpp
    src/jogo.cpp
    src/dlc.cpp
    src/assinatura.cpp
    src/erros.cpp
)

target_include_directories(loja_nucleo PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(loja_nucleo PRIVATE ${LOJA_AVISOS})

add_executable(loja_jogos src/main.cpp)
target_compile_options(loja_jogos PRIVATE ${LOJA_AVISOS})
target_link_libraries(loja_jogos PRIVATE loja_nucleo)

if(COM_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(loja_jogos_gui
        src/gui/main_gui.cpp
        src/gui/janela_loja.cpp
        src/gui/janela_loja.hpp
    )
    target_compile_options(loja_jogos_gui PRIVATE ${LOJA_AVISOS})
    target_link_libraries(loja_jogos_gui PRIVATE loja_nucleo Qt6::Widgets)
endif()
