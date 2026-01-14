// directives for compiler to find all required files and called functions
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

// this is the main function that will be executed on the RP2350
int main() {
    stdio_init_all();

    /* checks if the Wi-Fi init fails, and breaks out of main function with
	 -1 return (-1 used to signal error to system)  */
    if (cyw43_arch_init()) {
	printf("Wi-Fi init failed");
	return -1;
    }

    // this while loop will run repeatedly after compiled and put onto the RP2350
    while(true) {    // creates an infinite loop
	cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1); // sends high signal to RP2350 LED (turns it on)
	sleep_ms(10);	// delay for 0.5 seconds (keeps LED on for 0.5 sec)
	cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);	// sends low signal to RP2350 LED (turns it off)
	sleep_ms(10);	// delay for 0.5 seconds (keeps LED off for 0.5 sec)
    }
}

