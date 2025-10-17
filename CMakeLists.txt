cmake_minimum_required(VERSION 3.16)
project(HungarianAlgorithm LANGUAGES CXX)

# Устанавливаем стандарт C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Указываем исходники
add_executable(HungarianAlgorithm
    main.cpp 
)

add_subdirectory(src)
add_subdirectory(tests)