// directives for compiler to find all required files and called functions
#include "pico/stdlib.h"

// THE PINS ARE INTENTIONALLY RE-MAPPED TO MAKE FOR AN CLEANER LAYOUT ON THE BREADBOARD
// THIS IS THE EXACT SAME CODE USED TO DEMO IN THE LAB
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
    int number;
    for (int i = 1; i <= 10; i++)
    {
      // The logic is to cycle through a switch case, where each case displays the sequential number
      number = i;
        switch (number)
	{
        case 1:
          gpio_put(B, 0); // sends high signal to B of the LED display (turns it on)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  break;
	case 2:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(B, 0); // sends low signal to B of the LED display (turns it off)
	  gpio_put(G, 0); // sends low signal to G of the LED display (turns it off)
	  gpio_put(E, 0); // sends low signal to E of the LED display (turns it off)
	  gpio_put(D, 0); // sends low signal to D of the LED display (turns it off)
	  break;
	case 3:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(B, 0); // sends low signal to B of the LED display (turns it off)
	  gpio_put(G, 0); // sends low signal to G of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  gpio_put(D, 0); // sends low signal to D of the LED display (turns it off)
	  break;
	case 4:
       	  gpio_put(F, 0); // sends low signal to F of the LED display (turns it off)
	  gpio_put(B, 0); // sends low signal to B of the LED display (turns it off)
	  gpio_put(G, 0); // sends low signal to G of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  break;
	case 5:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(F, 0); // sends low signal to F of the LED display (turns it off)
	  gpio_put(G, 0); // sends low signal to G of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  gpio_put(D, 0); // sends low signal to D of the LED display (turns it off)
	  break;
	case 6:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(F, 0); // sends low signal to F of the LED display (turns it off)
	  gpio_put(G, 0); // sends low signal to G of the LED display (turns it off)
	  gpio_put(E, 0); // sends low signal to E of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  gpio_put(D, 0); // sends low signal to D of the LED display (turns it off)
	  break;
	case 7:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(B, 0); // sends low signal to B of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  break;
	case 8:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(F, 0); // sends low signal to F of the LED display (turns it off)
	  gpio_put(B, 0); // sends low signal to B of the LED display (turns it off)
	  gpio_put(G, 0); // sends low signal to G of the LED display (turns it off)
	  gpio_put(E, 0); // sends low signal to E of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  gpio_put(D, 0); // sends low signal to D of the LED display (turns it off)
	  break;
	case 9:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(F, 0); // sends low signal to F of the LED display (turns it off)
	  gpio_put(B, 0); // sends low signal to B of the LED display (turns it off)
	  gpio_put(G, 0); // sends low signal to G of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  break;
	case 10:
          gpio_put(A, 0); // sends high signal to A of the LED display (turns it on)
	  gpio_put(F, 0); // sends low signal to F of the LED display (turns it off)
	  gpio_put(B, 0); // sends low signal to B of the LED display (turns it off)
	  gpio_put(E, 0); // sends low signal to E of the LED display (turns it off)
	  gpio_put(C, 0); // sends low signal to C of the LED display (turns it off)
	  gpio_put(D, 0); // sends low signal to D of the LED display (turns it off)
	  break;
	default:
	  clear_pins();
	  break;
	} // end switch

      sleep_ms(1000);	// delay for 1 second (keeps LED off for 0.5 sec)
      clear_pins();
      } // end for

    } // end of while

    return 0;
} // end of main

