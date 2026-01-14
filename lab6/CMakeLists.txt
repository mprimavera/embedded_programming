cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(my_blink C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()



#----------------------------------------------------#
#---------------------File_1-------------------------#
#----------------------------------------------------#
add_executable(HW6_Q9
  HW6_Q9.c
)


pico_enable_stdio_usb(HW6_Q9 1)
pico_enable_stdio_uart(HW6_Q9 0)

target_link_libraries(HW6_Q9
	pico_stdlib
	hardware_adc
	hardware_pwm
	)

pico_add_extra_outputs(HW6_Q9)
#----------------------------------------------------#
#----------------------------------------------------#
#----------------------------------------------------#






#----------------------------------------------------#
#---------------------File_2-------------------------#
#----------------------------------------------------#
add_executable(HW6_Q10
  HW6_Q10.c
)

pico_enable_stdio_usb(HW6_Q10 1)
pico_enable_stdio_uart(HW6_Q10 0)

target_link_libraries(HW6_Q10
	pico_stdlib
	hardware_adc
	hardware_pwm
	hardware_i2c
	)

pico_add_extra_outputs(HW6_Q10)
#----------------------------------------------------#
#----------------------------------------------------#
#----------------------------------------------------#

