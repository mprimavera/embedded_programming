// directives for compiler to find all required files and called functions
#include "pico/stdlib.h"

const int C = 13; // create variable for mapping from GPIO13 to LED C
const int D = 14; // create variable for mapping from GPIO14 to LED D
const int E = 15; // create variable for mapping from GPIO15 to LED E
const int G = 16; // create variable for mapping from GPIO16 to LED G
const int F = 17; // create variable for mapping from GPIO17 to LED F
const int A = 18; // create variable for mapping from GPIO18 to LED A
const int B = 19; // create variable for mapping from GPIO19 to LED B

int pins[7] = {C, D, E, G, F, A, B}; // creates global array for pins

// function to set all pins to 1 so the display is completely off
int clear_pins()
{
  for(int i = 0; i < 7; i++)
  {
    gpio_init(pins[i]); // initialize each pin as a GPIO
    gpio_set_dir(pins[i], GPIO_OUT); // set each pin as an output
    gpio_put(pins[i], 1); // sets all the pins to high to turn off all LEDs
  }
  return 0;
}

// this is the main function that will be executed on the RP2350
int main() 
{

  clear_pins();

  // this while loop will run repeatedly after compiled and put onto the RP2350
  while(true) // creates an infinite loop
  {
    gpio_put(A, 0); // Turns on top bar of LED
    gpio_put(B, 0); // Turns on top bar of LED
    gpio_put(C, 0); // Turns on top bar of LED
    gpio_put(D, 0); // Turns on top bar of LED
    gpio_put(E, 0); // Turns on top bar of LED
    gpio_put(F, 0); // Turns on top bar of LED
    gpio_put(G, 0); // Turns on top bar of LED
    sleep_ms(600000000); // 100,000 minute delay

    } // end of while

    return 0;
} // end of main

