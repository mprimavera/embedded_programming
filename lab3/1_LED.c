// directives for compiler to find all required files and called functions
#include "pico/stdlib.h"

const int PIN = 18; // create variable for mapping from GPIO20 to LED

// this is the main function that will be executed on the RP2350
int main() 
{
  gpio_init(PIN); // initialize pin as a GPIO
  gpio_set_dir(PIN, GPIO_OUT); // set pin as an output
  gpio_put(PIN, 1); // sets the pin to high to turn off LED
  gpio_put(PIN, 0); // turns on LED
    return 0; // signals exit status success to the operating system
} // end of main



