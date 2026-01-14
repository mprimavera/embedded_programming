cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(my_blink C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(lab2
  lab2.c
)

target_link_libraries(lab2
	pico_stdlib
	pico_cyw43_arch_none
	)

pico_add_extra_outputs(lab2)



add_executable(1_LED_test
  1_LED_test.c
)

target_link_libraries(1_LED_test
	pico_stdlib
	pico_cyw43_arch_none
	)

pico_add_extra_outputs(1_LED_test)




add_executable(7_LED_test
  7_LED_test.c
)

target_link_libraries(7_LED_test
	pico_stdlib
	pico_cyw43_arch_none
	)

pico_add_extra_outputs(7_LED_test)





add_executable(HW2_Q10
  HW2_Q10.c
)

target_link_libraries(HW2_Q10
	pico_stdlib
	pico_cyw43_arch_none
	)

pico_add_extra_outputs(HW2_Q10)
