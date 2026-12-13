cmake_minimum_required(VERSION 3.16)
project(ProjetoPOO_RPG VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CONSTRUIR_GUI "Compilar a interface grafica em Qt6" ON)

set(PORTAO_AVISOS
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

add_library(rpg_lib
    src/Personagem.cpp
    src/Mago.cpp
    src/Guerreiro.cpp
    src/Inimigo.cpp
    src/Arma.cpp
    src/Combate.cpp
)

target_include_directories(rpg_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(rpg_lib PRIVATE ${PORTAO_AVISOS})

add_executable(rpg_app src/main.cpp)
target_link_libraries(rpg_app PRIVATE rpg_lib)
target_compile_options(rpg_app PRIVATE ${PORTAO_AVISOS})

if(CONSTRUIR_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(rpg_gui 
        src/main_gui.cpp
        src/JanelaArena.cpp
    )

    target_link_libraries(rpg_gui PRIVATE rpg_lib Qt6::Widgets)
    target_compile_options(rpg_gui PRIVATE ${PORTAO_AVISOS})
endif()