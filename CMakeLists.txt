cmake_minimum_required(VERSION 3.16)
project(embedded_c_peripheral_toolkit LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(peripherals STATIC
    modules/spi/spi.c
    modules/temperature/temperature.c
    modules/adc/adc.c)
target_include_directories(peripherals PUBLIC modules/spi modules/temperature modules/adc)
if(MSVC)
    target_compile_options(peripherals PRIVATE /W4)
else()
    target_compile_options(peripherals PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(peripheral_demo examples/demo.c)
target_link_libraries(peripheral_demo PRIVATE peripherals)

include(CTest)
if(BUILD_TESTING)
    add_executable(peripheral_tests tests/test_modules.c)
    target_link_libraries(peripheral_tests PRIVATE peripherals)
    add_test(NAME peripheral_tests COMMAND peripheral_tests)
endif()
