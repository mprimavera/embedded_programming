/* --------------------------------------------------------------
---------------------------Directives----------------------------
---------------------------------------------------------------*/
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
----------------------Timer Data Structures----------------------
---------------------------------------------------------------*/

// creates a repeating timer data structure
struct repeating_timer my_timer;
// creates a repeating time for ADC reads
struct repeating_timer pwm_reading;
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
--------------------------Pin Mapping----------------------------
---------------------------------------------------------------*/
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
// create variable for mapping from GPIO20 to LED BUTTON
const int PWM_READ = 3;
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
-------------------------Global Arrays---------------------------
---------------------------------------------------------------*/
// LED display pins array`
int gpio_pins[8] = {A, B, C, D, E, F, G, DP};
// LED anodes array
int anodes[4] = {21, 10, 11, 12};
// array for cycling through digits to display on each LED segment
int digits_to_display[4] = {0, 0, 0, 0};
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
-------------------LED Segment to Digit Mapping------------------
---------------------------------------------------------------*/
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
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
--------------------------Global Numbers-------------------------
---------------------------------------------------------------*/
// counter for cycling through DIG 1 - 4
unsigned int counter = 0;
// anode pin variable for calling the display_digit() function
int anode_dig_pin;
// switch direction for current
int switch_direction = 0;
// variable for the state of the button being pressed or not
int button_pressed = 0;
// debugging value for printing on intervals without sleep_ms()
int tick_tock = 0;

int display_RPM = 1234;
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
--------------------------PWM Variables--------------------------
---------------------------------------------------------------*/
// variables used in setting up PWM
int slice_number;
// the Pico 2 W internal clock speed
const int internal_clock_frequency = 150000000;
// set the desired PWM frequency
int frequency = 10000;
// variable for calculating wrap in PWM setup
int wrap = 0;
// set initial number of high cycles (duty cycle count)
float duty_cycle = 0.50;
// level (number of high signlals for PWM)
int level = 0;
// variable for calculating the motor RPMs
int pwm_count = 0;
// variable for setting PWM reading interval length
const int pwm_read_rate = 1000;
// declares freq_slice globally for usage in both the initialization then the timer reading
int freq_slice;
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
--------------------------RPM Variables--------------------------
---------------------------------------------------------------*/
// conversion ratio of gear rotations per motor rotations
const float gear_rotations_per_motor_rotation = (1.0/43.8);
// target RPMs
const int target_RPM = 100;
// proportional constant coefficient

/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
---------------Function to Initialize All Pins-------------------
---------------------------------------------------------------*/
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
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
---------------------Function to Clear All Pins------------------
---------------------------------------------------------------*/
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
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
------------Function to Display Digits on LED Display------------
---------------------------------------------------------------*/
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
  }
  gpio_put(DP, 1);

  return 0;
}
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
----------------Display Digits on LED on Interrupt---------------
---------------------------------------------------------------*/
bool display_digits(struct repeating_timer *t)
{

  // sets position 1 of display digit array to the first value of display_percent
  digits_to_display[0] = (display_RPM / 1000) % 10;
  // sets position 2 of display digit array
  digits_to_display[1] = (display_RPM / 100) % 10;
  // sets position 3 of display digit array
  digits_to_display[2] = (display_RPM / 10) % 10;
  // sets position 4   of display digit array
  digits_to_display[3] = display_RPM % 10;

  // cycles through the anodes for displaying the proper decimal place
  anode_dig_pin = (counter % 4);
  // increments counter
  counter++;

  // calls display_digit() with the correct anode and digit values
  display_digit(anode_dig_pin, digits_to_display[anode_dig_pin]);

  return true;
}
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
------------------------PWM Counter Setup------------------------
---------------------------------------------------------------*/
void init_counter(int pin_in)
{ 
  // I used online resources for looking up exactly what every piece of this function does
  // sets freq_slice to the slice that pin_in is connected to
  freq_slice = pwm_gpio_to_slice_num(pin_in);
  // sets pin_in to PWM functionality
  gpio_set_function(pin_in, GPIO_FUNC_PWM);
  // initializes a pwm_config variable cfg to the default type defined in SDK
  pwm_config cfg = pwm_get_default_config();
  // triggers the PWM counter on rising edges of the slice's B pin
  pwm_config_set_clkdiv_mode(&cfg, PWM_DIV_B_RISING);
  // divides the system clock down by 1, in other words it doesn't alter the frequency
  pwm_config_set_clkdiv(&cfg, 1);
  // initializes the freq_slice with the cfg variable
  pwm_init(freq_slice, &cfg, false);
}

/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/




/* --------------------------------------------------------------
------------------PI Controller Timer Interrupt------------------
---------------------------------------------------------------*/
uint16_t read_freq(int msec)
{
  // sets the counter to zero
  pwm_set_counter(freq_slice, 0);
  // enables the PWM slice
  pwm_set_enabled(freq_slice, true);
  // pause for msec miliseconds (set to 1000 = 1 second pause)
  sleep_ms(msec);
  // stops counting the rising edges on the pin
  pwm_set_enabled(freq_slice, false);
  // gets the slice's count and sets it to the variable pwm_count
  pwm_count = pwm_get_counter(freq_slice);
  // converts the encoder count to RPMs and sets it to the LED display's function variable
  display_RPM = (pwm_count / (700.0 / 60.0));
  // prints the display_RPM to minicom
  printf("%d\n", display_RPM);
  // returns the encoder count to the function's caller
  return pwm_count;
}
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/

/* --------------------------------------------------------------
--------------------------Main Loop------------------------------
---------------------------------------------------------------*/
int main()
{

  //-----------------------Initializations-----------------------

  // initialize pins for LED display
  init_pins();
  
  // initialize the in/out functionality for minicom use
  stdio_init_all();

  // initialize the PWM read functionality
  init_counter(PWM_READ);
  

  /*-----------------------------PWM Setup-----------------------*/
  // sets GPIO 0 and 1 to PWM
  gpio_set_function(0, GPIO_FUNC_PWM);
  
  // set the variable to the PWM slice on GPIO 0
  uint slice_num = pwm_gpio_to_slice_num(0);
  // sets global variable slice_number to slice_num for calls outside of main
  slice_number = slice_num;
  wrap = internal_clock_frequency / frequency;
  // sets rollover count for the desired clock frequency
  level = duty_cycle * (wrap + 1);
  // subtract 1 because 0 is included
  pwm_set_wrap(slice_num, wrap-1);

  // creates the set point
  // i.e. sets duty cycle to be high for level
  pwm_set_chan_level(slice_num, PWM_CHAN_A, level); // initialize to 0 to start
  
  // turns on the PWM signal
  pwm_set_enabled(slice_num, true);


  /*--------------------------Timer Setups-----------------------*/

  // creates timer interrupt to take an PWM reading in 1000 ms second intervals
  // add_repeating_timer_ms(pwm_read_rate, pwm_timer, NULL, &pwm_reading);
  
  // creates timer interrupt to display a reading in 5 ms second intervals
  add_repeating_timer_ms(5, display_digits, NULL, &my_timer);
  
  // variable for holding the count of encoder pulses
  uint16_t count = 0; 
  // time frame to count encoder pulses
  int window_ms = 1000;
  // Desired RPM
  int set_point = 100; 
  // sp_pwm is the level value (high pulses) based on desired RPM
  int sp_pwm = (int) ((set_point * 49.809) + 1860.6);
  // variables for error calculation
  int error = 0, prev_error = 0;  
  // proportional coefficient
  float kp = 1.6;  
  // integral coefficient
  float ki = 0.25; 
  // derivative coefficient
  int kd = 0;  
  // creates variable for current level value (pwm high pulses)
  int current_pwm = sp_pwm;   
  // variables for calculating the next level valeu (pwm high values)
  int next_pwm = 0, p_out = 0, i_out = 0;


  // this while loop will run repeatedly after compiled and put onto the RP2350
  while(true) // creates an infinite loop
  {
    // gets the encoder count values from the last second
    count = (int) read_freq(window_ms);
    // calculates the level error based on encoder counts
    error = sp_pwm - (int) ((4.27 * count) + 1835);
    // error adjustment based on RPM-consistency readings
    p_out = (int) (kp * error);
    /* creates a running total of the error,
    and adjusts it (ki) based on RPM-consistency readings */
    i_out = (int) (ki * (error + prev_error)); 
    /* uses the next_pwm variable to store sum of
    the current pwm and PI adjustments */
    next_pwm = current_pwm + p_out + i_out; 
    // sets the level to the new quantity of high pulses, next_pwm
    pwm_set_chan_level(slice_num, PWM_CHAN_A, next_pwm);
    // updates current_pwm to the new PWM level
    current_pwm = next_pwm;  
    // updates the previous error for the integral term's running total
    prev_error = error;  
    
  } // end of while

    return 0;
} // end of main
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/

