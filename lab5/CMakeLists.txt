cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(my_blink C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(HW5_Q9
  HW5_Q9.c
)

target_link_libraries(HW5_Q9
	pico_stdlib
	hardware_adc
	hardware_pwm
	)

pico_add_extra_outputs(HW5_Q9)



add_executable(HW5_Q10
  HW5_Q10.c
)

pico_enable_stdio_usb(HW5_Q10 1)
pico_enable_stdio_usb(HW5_Q10 0)

target_link_libraries(HW5_Q10
	pico_stdlib
	hardware_adc
	hardware_pwm
	)

pico_add_extra_outputs(HW5_Q10)



