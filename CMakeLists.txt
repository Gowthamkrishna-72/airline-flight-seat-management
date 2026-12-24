cmake_minimum_required(VERSION 3.10)
project(AirlineFlightSeatSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /WX)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wextra -Werror)
endif()

add_library(airline_core STATIC
    src/flight.cpp
    src/seats.cpp
    src/utils.cpp
)
target_include_directories(airline_core PUBLIC src)

add_executable(airline_system src/main.cpp)
target_link_libraries(airline_system PRIVATE airline_core)

enable_testing()
add_executable(test_runner tests/test_main.cpp)
target_link_libraries(test_runner PRIVATE airline_core)
add_test(NAME AirlineUnitTests COMMAND test_runner WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
