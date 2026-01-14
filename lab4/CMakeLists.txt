cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(my_blink C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(HW4_Q9
  HW4_Q9.c
)

target_link_libraries(HW4_Q9
	pico_stdlib
	hardware_adc
	)

pico_add_extra_outputs(HW4_Q9)


add_executable(HW4_Q10
  HW4_Q10.c
)

target_link_libraries(HW4_Q10
	pico_stdlib
	hardware_adc
	hardware_pwm
	)

pico_add_extra_outputs(HW4_Q10)


