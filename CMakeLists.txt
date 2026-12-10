cmake_minimum_required(VERSION 3.16)
project(expression-interpreter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(interpreter main.cpp
        Splitter.h
        Splitter.cpp
        Piece.h
        Memory.h
        Node.h
        TreeBuilder.h
        TreeBuilder.cpp)

if (MSVC)
    target_compile_options(interpreter PRIVATE /W4)
else ()
    target_compile_options(interpreter PRIVATE -Wall -Wextra)
endif ()

# With MinGW the .exe must run without its DLL files.
if (MINGW)
    target_link_options(interpreter PRIVATE -static)
endif ()

enable_testing()
find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_test(NAME interpreter
        COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/test/test.py $<TARGET_FILE:interpreter>)
