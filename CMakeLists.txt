cmake_minimum_required(VERSION 3.13)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/w5500_import.cmake)

project(Rp-2040-example)

set(CMAKE_C_STANDARD 11)

pico_sdk_init()

add_executable(${PROJECT_NAME} example.c)

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

target_link_libraries(${PROJECT_NAME} 
    rp2040-w5500
    pico_stdlib
)

pico_add_extra_outputs(${PROJECT_NAME})

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/tests/tcp_echo)
