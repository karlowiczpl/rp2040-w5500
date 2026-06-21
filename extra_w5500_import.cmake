cmake_minimum_required(VERSION 3.16)

set(SOURCES
  ${CMAKE_CURRENT_LIST_DIR}/src/nvs.c
  ${CMAKE_CURRENT_LIST_DIR}/src/dhcp.c
)

add_library(extra-rp2040-w5500 STATIC ${SOURCES})

target_include_directories(extra-rp2040-w5500 PUBLIC
  ${CMAKE_CURRENT_LIST_DIR}/inc/
)

target_link_libraries(extra-rp2040-w5500 PUBLIC
  rp2040-w5500

  hardware_flash
  hardware_sync
)
