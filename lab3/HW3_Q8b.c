// directives for compiler to find all required files and called functions
#include "pico/stdlib.h"

// THE PINS ARE INTENTIONALLY RE-MAPPED TO MAKE FOR AN CLEANER LAYOUT ON THE BREADBOARD
const int A = 18; // create variable for mapping from GPIO18 to LED A
const int B = 19; // create variable for mapping from GPIO19 to LED B
const int C = 13; // create variable for mapping from GPIO13 to LED C
const int D = 14; // create variable for mapping from GPIO14 to LED D
const int E = 15; // create variable for mapping from GPIO15 to LED E
const int F = 17; // create variable for mapping from GPIO17 to LED F
const int G = 16; // create variable for mapping from GPIO16 to LED G
const int BUTTON = 20; // create variable for mapping from GPIO20 to LED BUTTON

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


// sets a variable to keep previous state of button
int button_pressed = 0;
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


/* function that will loop through each of the pins for a given number and turn
   them on or off to display the proper number */
int increment(int number)
{
  for(int i = 0; i < 7; i++)
  {
    gpio_put(pins[i], numbers[number][i]); // turns on and off the proper LEDs to create the number
  }
  return 0;
}


// main function that will be executed on the RP2350
int main()
{

  // initialize pins for LED display
  init_pins();

  // initialize and set the direction for the button GPIO pin
  gpio_init(BUTTON);
  gpio_set_dir(BUTTON, GPIO_IN);


  // this while loop will run repeatedly after compiled and put onto the RP2350
  while(true) // creates an infinite loop
  {

    /* waits for button push, and will call the increment() function for the correct
       number to display */
    if (gpio_get(BUTTON) == 0 && button_pressed == 0)
    {
      sleep_ms(3); // debouncing delay
      if (gpio_get(BUTTON) == 0 && button_pressed == 0)
      {
        // sets the button state variable to pressed so it will not increment until depressed again
        button_pressed = 1;
        counter++; // increments counter to calculate sequential number to display
        increment(counter % 10); // calls the increment() function with the correct value to display
      }
    }


    // resets previous state variable to button not pressed when BUTTON  is released
    if (gpio_get(BUTTON) == 1 && button_pressed == 1)
    {
      sleep_ms(3);
        if (gpio_get(BUTTON) == 1 && button_pressed == 1)
        {
          button_pressed = 0;
        }
    }


    } // end of while

    return 0;
} // end of main

