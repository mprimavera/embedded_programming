/*-------------------------Directives---------------------------*/
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*--------------------Timer Data Structures---------------------*/
// creates a repeating timer data structure
struct repeating_timer my_timer;
// creates a repeating time for ADC reads
struct repeating_timer adc_reading;
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*------------------------Pin Mapping---------------------------*/
// maps pins to LED segment names for enhanced readability of code
const int A = 19;
const int B = 18;
const int C = 17;
const int D = 16;
const int E = 15;
const int F = 14;
const int G = 13;
const int DP = 20;
#define ADC_GPIO 26
// the Pico 2 W internal clock speed
const int internal_clock_frequency = 150000000;
// create variable for mapping from GPIO20 to LED BUTTON
const int BUTTON = 8;
// variable for the state of the button being pressed or not
int button_pressed = 0;
// variable for the direction of the current either 1 or 0
int DIRECTION = 1;

/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*------------------------Global Arrays-------------------------*/
// LED display pins array`
int gpio_pins[8] = {A, B, C, D, E, F, G, DP};
// LED anodes array
int anodes[4] = {9, 10, 11, 12};
// array for cycling through digits to display on each LED segment
int digits_to_display[4] = {0, 0, 0, 0};
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*----------------LED Segment to Digit Mapping------------------*/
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
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*------------------------Global Numbers-----------------------*/
// counter for cycling through DIG 1 - 4
unsigned int counter = 0;
// anode pin variable for calling the display_digit() function
int anode_dig_pin, pwm_high_cycles, display_percent, slice_number, pwm_rollover_count;
// set the desired PWM frequency
int pwm_frequency = 10000;
// switch direction for current
int switch_direction = 0;

/*--------------------------ADC Variables------------------------*/
// value of 2^15 - 1, which is the max of the range the ADC can output
float adc_scaler = 4095.0;
// variables for ADC to voltage conversion
float adc_value, ratio;
// counter to cycle through ADC readings and calculate an average every 100 mS
unsigned int adc_counter = 0;
// ADC average initialized to zero so zero is the first value sent for the PWM high count
int adc_average = 0;
// sum of ADC reads to be averaged every 100 mS
int adc_sum = 0;
// variable for ADC read rate in mS
int adc_read_rate = 5;
// time duration to take ADC readings to sum for an average in mS
int adc_averaging_time = 100;
// calculate the number of ADC readings to take for averaging ONCE
int adc_averaging_count = 100 / 5; // = (adc_averaging_time / adc_read_rate)
/* --------------------------------------------------------------
---------------------------------------------------------------*/




/*------------------Function to Initialize All Pins-------------*/
int init_pins()
{
  // sets all LED pins to low
  for(int i = 0; i < 8; i++)
  {
    // initialize each display pin as a GPIO
    gpio_init(gpio_pins[i]);
    // set each display pin as an output
    gpio_set_dir(gpio_pins[i], GPIO_OUT);
    // sets all the display pins to low to turn off all LEDs
    gpio_put(gpio_pins[i], 0);
  }

  // sets all anode pins to low (after LEDs so current doesn't flow backwards through LED)
  for(int i = 0; i < 4; i++)
  {
    // initialize each anode pin as a GPIO
    gpio_init(anodes[i]);
    // set each anode pin as an output
    gpio_set_dir(anodes[i], GPIO_OUT);
    // powers off all anodes
    gpio_put(anodes[i], 0);
  }

  return 0;
}
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*--------------------Function to Clear All Pins---------------*/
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
    // powers off all anodes
    gpio_put(anodes[i], 0);
  }

  return 0;
}
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*----------Function to Display Digits on LED Display----------*/
int display_digit(int anode, int digit)
{
  // sets all pins to 0 to clear out the screen
  clear_pins();
  // powers the proper anode
  gpio_put(anodes[anode], 1);

  // sets the proper pin value on each iteration
  for(int i = 0; i < 7; i++)
  {
    gpio_put(gpio_pins[i], numbers[digit][i]);

    // turns on decimal point on first display digit
    if(anode == 2)
    {
      gpio_put(DP, 0);
    }

    // turns off decimal point on second, third and fourth display digit
    if(anode != 2)
    {
      gpio_put(DP, 1);
    }

  }

  return 0;
}
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*----------------ADC Reading on Timer Interrupt---------------*/
bool adc_timer(struct repeating_timer *t)
{

  // reads the ADC value
  adc_value = adc_read();
  // keep a running sum of the ADC reads for averaging
  adc_sum += adc_value;
  // increment the counter for averaging
  adc_counter += 1;
  // takes the average of the adc_sum when the counter hits adc_averaging_count
  if(adc_counter == adc_averaging_count)
  {
    // sets adc_average to the average of the last 20 readings
    adc_average = (adc_sum / adc_averaging_count);
    // resets the adc_sum variable for the next averaging cycle
    adc_sum = 0;
    // resets the counter to zero for the next averaging cycle
    adc_counter = 0;
  }
  
  // gets the ratio of the average ADC reading over quantity of ADC values possible
  ratio = (adc_average / adc_scaler);
  // calculates the number of cycles to set high to have a duty cycle at the % of the ADC reading
  pwm_high_cycles = ratio * pwm_rollover_count;
  // creates an int from the ratio to display as percent, with 3 significant figures
  display_percent = ratio * 1000;

  // sets the duty cycle (number of cycles to keep high out of 15000)
  // switch channels on button press
  if(switch_direction)
  {
    pwm_set_chan_level(slice_number, PWM_CHAN_A, pwm_high_cycles); // initialize to 0 to start
    pwm_set_chan_level(slice_number, PWM_CHAN_B, 0); // initialize to 0 to start
  }
  if(!switch_direction)
  {
    pwm_set_chan_level(slice_number, PWM_CHAN_B, pwm_high_cycles); // initialize to 0 to start
    pwm_set_chan_level(slice_number, PWM_CHAN_A, 0); // initialize to 0 to start
  }
  return true;

}
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*----------------Display Digits on LED on Interrupt-----------*/
bool display_digits(struct repeating_timer *t)
{

  // sets position 1 of display digit array to the first value of display_percent
  digits_to_display[0] = (display_percent / 1000) % 10;
  // sets position 2 of display digit array
  digits_to_display[1] = (display_percent / 100) % 10;
  // sets position 3 of display digit array
  digits_to_display[2] = (display_percent / 10) % 10;
  // sets position 4   of display digit array
  digits_to_display[3] = display_percent % 10;

  // cycles through the anodes for displaying the proper decimal place
  anode_dig_pin = (counter % 4);
  // increments counter
  counter++;

  // calls display_digit() with the correct anode and digit values
  display_digit(anode_dig_pin, digits_to_display[anode_dig_pin]);

  return true;
}
/* --------------------------------------------------------------
---------------------------------------------------------------*/



/*-----------------Main Loop for Initializations---------------*/
int main()
{
  // initialize ADC
  adc_init();
  // disables shared pin as IO
  adc_gpio_init(ADC_GPIO);
  // selects GPIO26 as ADC0
  adc_select_input(0);

  // initialize pins for LED display
  init_pins();
  
  // initialize the in/out functionality
  stdio_init_all();


  //------------------- PWM Setup --------------------
  // sets GPIO 0 and 1 to PWM
  gpio_set_function(0, GPIO_FUNC_PWM);
  gpio_set_function(1, GPIO_FUNC_PWM);
  
  // set the variable to the PWM slice on GPIO 0
  uint slice_num = pwm_gpio_to_slice_num(0);
  // sets global variable slice_number to slice_num for calls outside of main
  slice_number = slice_num;
  // sets rollover count for the desired clock frequency
  pwm_rollover_count = internal_clock_frequency / pwm_frequency;
  // subtract 1 because 0 is included
  pwm_rollover_count -= 1;
  pwm_set_wrap(slice_num, pwm_rollover_count);

  // creates the set point
  // i.e. duty cycle
  pwm_set_chan_level(slice_num, PWM_CHAN_A, 0); // initialize to 0 to start
  pwm_set_chan_level(slice_num, PWM_CHAN_B, 0); // initialize to 0 to start
  
  // turns on the PWM signal
  pwm_set_enabled(slice_num, true);





  //-------------------Timer Setup------------------------
  // creates timer interrupt to take an ADC reading in 500 ms second intervals
  add_repeating_timer_ms(adc_read_rate, adc_timer, NULL, &adc_reading);
  // creates timer interrupt to display an ADC reading in 5 ms second intervals
  add_repeating_timer_ms(5, display_digits, NULL, &my_timer);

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
        printf("Button Pressed\n");
        switch_direction = !switch_direction;        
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
/* --------------------------------------------------------------
---------------------------------------------------------------*/


