cmake_minimum_required(VERSION 3.16)

project(
    HurtipVector
    VERSION 0.1.0
    DESCRIPTION "Vector mathematics library for Hurtip"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hurtip_vector STATIC
    src/vector.cpp
)

add_library(Hurtip::Vector ALIAS hurtip_vector)

target_compile_features(hurtip_vector PUBLIC cxx_std_17)

target_include_directories(hurtip_vector PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set_target_properties(hurtip_vector PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

if(MSVC)
    target_compile_options(hurtip_vector PRIVATE /W4)
else()
    target_compile_options(hurtip_vector PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# Preserve separate floating-point operations.
if(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    target_compile_options(hurtip_vector PRIVATE
        -ffp-contract=off
    )
endif()

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

option(BUILD_EXAMPLES "Build Vector usage examples" OFF)

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
