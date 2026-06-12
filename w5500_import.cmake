cmake_minimum_required(VERSION 3.16)

set(SOURCES
  ${CMAKE_CURRENT_LIST_DIR}/src/w5500.c
  ${CMAKE_CURRENT_LIST_DIR}/src/hardware.c
  ${CMAKE_CURRENT_LIST_DIR}/src/ethernet.c
)

add_library(rp2040-w5500 STATIC ${SOURCES})

target_include_directories(rp2040-w5500 PUBLIC
  ${CMAKE_CURRENT_LIST_DIR}/inc/
)

target_link_libraries(rp2040-w5500 PUBLIC
  hardware_spi
  hardware_watchdog
  
  pico_stdlib
)
