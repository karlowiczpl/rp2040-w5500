add_executable(echo_test
     tcp_echo.c
)

target_link_libraries(echo_test 
  pico_stdlib 
  rp2040-w5500
)

pico_add_extra_outputs(echo_test)
