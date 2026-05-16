cmake_minimum_required(VERSION 3.10)
project(AlgorithmSuite CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
if(MSVC)
    add_compile_options(/W3 /O2)
else()
    add_compile_options(-Wall -O2)
endif()

# Source files
set(SOURCES src/main.cpp)

# Include headers from src/
include_directories(src)

# Executable
add_executable(algorithm_suite ${SOURCES})

# Optional: run target
add_custom_target(run
    COMMAND algorithm_suite
    DEPENDS algorithm_suite
    WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
    COMMENT "Running Algorithm Suite tests and benchmarks..."
)
