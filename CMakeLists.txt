cmake_minimum_required(VERSION 3.16)
project(Hammurabi_clone)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Hammurabi_clone
        main.cpp
        GameApp.cpp
        core/GameLogic.cpp
        core/GameRepository.cpp
        ui/ConsoleUI.cpp
        ui/validation/Validation.cpp
)

target_include_directories(Hammurabi_clone PRIVATE
        .
        core
        ui
        ui/validation
        utils
)

if (MSVC)
    target_compile_options(Hammurabi_clone PRIVATE /utf-8 /permissive-)
endif()
