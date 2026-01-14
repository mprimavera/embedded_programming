// directives for compiler to find all required files and called functions
#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"

// creates a repeating timer data structure
struct repeating_timer my_timer;
// creates a repeating time for ADC reads
struct repeating_timer adc_reading;

// maps pins to constants for enhanced readability of code
const int A = 19; // create variable for mapping from GPIO18 to LED A
const int B = 18; // create variable for mapping from GPIO19 to LED B
const int C = 17; // create variable for mapping from GPIO13 to LED C
const int D = 16; // create variable for mapping from GPIO14 to LED D
const int E = 15; // create variable for mapping from GPIO15 to LED E
const int F = 14; // create variable for mapping from GPIO17 to LED F
const int G = 13; // create variable for mapping from GPIO16 to LED G
const int DP = 20; // create variable for mapping from GPIO20 to LED DP
#define ADC_GPIO 26 // creates a macro constant for the GPIO pin to enhance code readabilty

// creates 2 global arrays for GPIO pins
int gpio_pins[8] = {A, B, C, D, E, F, G, DP}; // LED display pins array
int anodes[4] = {9, 10, 11, 12}; // LED anodes array

// binary sequence for the LEDs to form the numbers 1 through 10
// column values:      A  B  C  D  E  F  G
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


unsigned int counter = 0; // variable for cycling through DIG 1 - 4
unsigned int adc_read_int; // creates an unsigned int for the ADC reads
float adc_scaler = 4095.0; // value of 2^15, which is the max of the range of values the ADC can output
float adc_value, voltage;

int anode_dig_pin; // anode pin variable for calling the display_digit() function
int digits_to_display[4] = {0, 0, 0, 0}; // array for cycling through digits to display on each LED segment


// function to initialize all pins
int init_pins()
{
  // sets all LED pins to low
  for(int i = 0; i < 8; i++)
  {
    gpio_init(gpio_pins[i]); // initialize each display pin as a GPIO
    gpio_set_dir(gpio_pins[i], GPIO_OUT); // set each display pin as an output
    gpio_put(gpio_pins[i], 0); // sets all the display pins to low to turn off all LEDs
  }

  // sets all anode pins to low (after LEDs so current doesn't flow backwards through LED)
  for(int i = 0; i < 4; i++)
  {
    gpio_init(anodes[i]); // initialize each anode pin as a GPIO
    gpio_set_dir(anodes[i], GPIO_OUT); // set each anode pin as an output
    gpio_put(anodes[i], 0); // powers off all anodes
  }

  return 0;
}


// clears all pins to 0 = low, so the display is completely off (prevents current flowing in the wrong direction)
int clear_pins()
{
  // sets all LED pins to low
  for(int i = 0; i < 8; i++)
  {
    gpio_put(gpio_pins[i], 0); // sets all the display pins to low to turn off all LEDs
  }

  // sets all anode pins to low (after LEDs so current doesn't flow backwards through LED)
  for(int i = 0; i < 4; i++)
  {
    gpio_put(anodes[i], 0); // powers off all anodes
  }

  return 0;
}

/* function that will loop through each of the pins for a given number and turn
   them on or off to display the proper number */
int display_digit(int anode, int digit)
{

  clear_pins(); // sets all pins to 0 to clear out the screen
  gpio_put(anodes[anode], 1); // powers the proper anode

  for(int i = 0; i < 7; i++)
  {
    gpio_put(gpio_pins[i], numbers[digit][i]); // sets the proper pin value on each iteration

    // turns on decimal point on first display digit
    if(anode == 0)
    {
      gpio_put(DP, 0);
    }

    // turns off decimal point on second, third and fourth display digit
    if(anode != 0)
    {
      gpio_put(DP, 1); // sets the proper pin value on each iteration
    }
  }

  return 0;
}


/* cb_timer function to take an ADC read on hardware timer interrupt */
bool adc_timer(struct repeating_timer *t)
{
  adc_value = adc_read(); // reads the ADC value
  voltage = (adc_value / adc_scaler) * 3.283  ; // converts the adc_value to a voltage
                                                // (actual max read with multimeter = 3.281 volts
  adc_read_int = voltage * 1000; // converts 4 significant figures of voltage to an int
  adc_read_int -= 3; // the zero value was 0.004 on the display
  return true;
}


/* cb_timer function to display ADC read value on timer interrupt */
bool display_digits(struct repeating_timer *t)
{

  digits_to_display[0] = (adc_read_int / 1000) % 10; // sets position 1 of display digit array
                                                     // to the first value of adc_read_int
  digits_to_display[1] = (adc_read_int / 100) % 10; // sets position 2 of display digit array
  digits_to_display[2] = (adc_read_int / 10) % 10; // sets position 3 of display digit array
  digits_to_display[3] = adc_read_int % 10; // sets position 4   of display digit array

  anode_dig_pin = (counter % 4); // cycles through the anodes for displaying the proper decimal place
  counter++; // increments counter

  display_digit(anode_dig_pin, digits_to_display[anode_dig_pin]); // calls the display_digit() with the correct value 
  return true;
}


// main function that will be executed on the RP2350
int main()
{

  adc_init(); // initialize ADC
  adc_gpio_init(ADC_GPIO); // disables shared pin as IO
  adc_select_input(0); // selects GPIO26 as ADC0

  // initialize pins for LED display
  init_pins();

  // creates timer interrupt to take an ADC reading in 500 ms second intervals
  add_repeating_timer_ms(500, adc_timer, NULL, &adc_reading);
  // creates timer interrupt to display an ADC reading in 5 ms second intervals
  add_repeating_timer_ms(5, display_digits, NULL, &my_timer);


  // this while loop will run repeatedly after compiled and put onto the RP2350
  while(true) // creates an infinite loop
  {

  } // end of while

    return 0;
} // end of main

