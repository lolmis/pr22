cmake_minimum_required(VERSION 3.10)
project(VirtualArchive)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавляем определение для Windows
if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

set(SOURCES
    src/main.cpp
    src/Resource.cpp
    src/File.cpp
    src/Directory.cpp
    src/Archive.cpp
    src/Logger.cpp
    src/Date.cpp
)

add_executable(VirtualArchive ${SOURCES})