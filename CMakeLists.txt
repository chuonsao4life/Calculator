cmake_minimum_required(VERSION 3.21)

project(Calculator
    VERSION 1.0.0
    DESCRIPTION "Simple Qt6 C++ Desktop Calculator"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)

add_library(calculator_lib STATIC
    src/CalculatorEngine.h
    src/CalculatorEngine.cpp
    src/CalculatorWindow.h
    src/CalculatorWindow.cpp
)

target_include_directories(calculator_lib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(calculator_lib PUBLIC
    Qt6::Widgets
)

if(MSVC)
    target_compile_options(calculator_lib PUBLIC /utf-8 /W4)
else()
    target_compile_options(calculator_lib PUBLIC -Wall -Wextra -Wpedantic)
endif()

add_executable(calculator
    src/main.cpp
)

target_link_libraries(calculator PRIVATE
    calculator_lib
)

set_target_properties(calculator PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

include(CTest)
if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/TestCalculatorEngine.cpp")
    find_package(Qt6 6.4 REQUIRED COMPONENTS Test)

    add_executable(test_calculator
        tests/TestCalculatorEngine.cpp
    )

    target_link_libraries(test_calculator PRIVATE
        calculator_lib
        Qt6::Test
    )

    add_test(NAME TestCalculatorEngine COMMAND test_calculator)
endif()
