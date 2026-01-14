cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(my_blink C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(HW3_Q8a
  HW3_Q8a.c
)

target_link_libraries(HW3_Q8a
	pico_stdlib
	)

pico_add_extra_outputs(HW3_Q8a)



add_executable(HW3_Q8b
  HW3_Q8b.c
)

target_link_libraries(HW3_Q8b
	pico_stdlib
	)

pico_add_extra_outputs(HW3_Q8b)






add_executable(HW3_Q9
  HW3_Q9.c
)

target_link_libraries(HW3_Q9
	pico_stdlib
	hardware_gpio
	hardware_timer
	)

pico_add_extra_outputs(HW3_Q9)
