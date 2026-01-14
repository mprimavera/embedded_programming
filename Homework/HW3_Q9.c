// directives for compiler to find all required files and called functions
#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/gpio.h"

// creates a repeating timer data structure
struct repeating_timer my_timer;

// THE PINS ARE INTENTIONALLY RE-MAPPED TO MAKE FOR AN CLEANER LAYOUT ON THE BREADBOARD
const int A = 18; // create variable for mapping from GPIO18 to LED A
const int B = 19; // create variable for mapping from GPIO19 to LED B
const int C = 13; // create variable for mapping from GPIO13 to LED C
const int D = 14; // create variable for mapping from GPIO14 to LED D
const int E = 15; // create variable for mapping from GPIO15 to LED E
const int F = 17; // create variable for mapping from GPIO17 to LED F
const int G = 16; // create variable for mapping from GPIO16 to LED G

// creates global array for pins
int pins[7] = {A, B, C, D, E, F, G};

// binary sequence for the LEDs to form the numbers 1 through 10
int numbers[10][7] = {{0, 0, 0, 0, 0, 0, 1}, // 0
                      {1, 0, 0, 1, 1, 1, 1}, // 1
                      {0, 0, 1, 0, 0, 1, 0}, // 2
                      {0, 0, 0, 0, 1, 1, 0}, // 3
                      {1, 0, 0, 1, 1, 0, 0}, // 4
                      {0, 1, 0, 0, 1, 0, 0}, // 5
                      {0, 1, 0, 0, 0, 0, 0}, // 6
                      {0, 0, 0, 1, 1, 1, 1}, // 7
                      {0, 0, 0, 0, 0, 0, 0}, // 8
                      {0, 0, 0, 1, 1, 0, 0}};// 9


/* creates a counter variable for cycling through numbers 1 - 10
   unsigned so it can cycle through infinitely times */
unsigned int counter = 0;


// function to set all pins to 1 so the display is completely off
int init_pins()
{
  for(int i = 0; i < 7; i++)
  {
    gpio_init(pins[i]); // initialize each pin as a GPIO
    gpio_set_dir(pins[i], GPIO_OUT); // set each pin as an output
    gpio_put(pins[i], 1); // sets all the pins to high to turn off all LEDs
  }
  return 0;
}


/* cb_timer function to increment counter and call increment()
   on hardware timer interrupt */
bool cb_timer( struct repeating_timer *t)
{
  counter++; // increments counter to calculate sequential number to display
  increment(counter % 10); // calls the increment() function with the correct value to display
  return true;
}


/* function that will loop through each of the pins for a given number and turn
   them on or off to display the proper number */
int increment(int number)
{
  for(int i = 0; i < 7; i++)
  {
    gpio_put(pins[i], numbers[number][i]); // sets the proper pin value on each itteration
  }
  return 0;
}


// main function that will be executed on the RP2350
int main()
{

  // initialize pins for LED display
  init_pins();

  // calls the timer function interrupt function to run at 1 second intervals
  add_repeating_timer_ms(1000, cb_timer, NULL, &my_timer);

  // this while loop will run repeatedly after compiled and put onto the RP2350
  while(true) // creates an infinite loop
  {

  } // end of while

    return 0;
} // end of main

