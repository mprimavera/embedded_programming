/* --------------------------------------------------------------
---------------------------Directives----------------------------
---------------------------------------------------------------*/
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/gpio.h"
#include "pico/rand.h"
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
----------------------Timer Data Structures----------------------
---------------------------------------------------------------*/

// creates a repeating timer data structure
struct repeating_timer my_timer;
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
// pins for ULN2003A communication
const int IN1 = 0;
const int IN2 = 1;
const int IN3 = 2;
const int IN4 = 3;
// create variable for mapping from GPIO20 to LED BUTTON
const int BUTTON = 9;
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
// array for ULN2003A pins
int in1_4[4] = {IN1, IN2, IN3, IN4};
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
-------------------LED Segment to Digit Mapping------------------
---------------------------------------------------------------*/
// binary sequence for the LEDs to form the numbers 1 through 10
// column values:      A  B  C  D  E  F  G
int numbers[11][7] = {{0, 0, 0, 0, 0, 0, 1}, // 0
                      {1, 0, 0, 1, 1, 1, 1}, // 1
                      {0, 0, 1, 0, 0, 1, 0}, // 2
                      {0, 0, 0, 0, 1, 1, 0}, // 3
                      {1, 0, 0, 1, 1, 0, 0}, // 4
                      {0, 1, 0, 0, 1, 0, 0}, // 5
                      {0, 1, 0, 0, 0, 0, 0}, // 6
                      {0, 0, 0, 1, 1, 1, 1}, // 7
                      {0, 0, 0, 0, 0, 0, 0}, // 8
                      {0, 0, 0, 1, 1, 0, 0},// 9
                      {1, 1, 1, 1, 1, 1, 0}}; // -
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
--------------------------Global Numbers-------------------------
---------------------------------------------------------------*/
// counter for cycling through DIG 1 - 4
uint8_t counter = 0;
// anode pin variable for calling the display_digit() function
int anode_dig_pin;
// variable for the state of the button being pressed or not
uint8_t button_pressed = 0;
// debugging value for printing on intervals without sleep_ms()
int display_RPM = 1234;
// wait variable for micropulse delay in ms
int  wait = 2000;
// variable to keep track of and display the degrees of the motor shaft
int motor_position = 0;
// temporary value for displaying negative values
int temp_display_digit;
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
  // temporary value so the negative accelerometer value is retained on each of
  // the faster display-timer loops
  temp_display_digit = motor_position;
  // case for negative numbers
  if(temp_display_digit >= 0)
  {
    // sets position 1 of display digit array to the first value of display_percent
    digits_to_display[0] = (temp_display_digit / 1000) % 10;
  }
  // positive numbers
  else if (temp_display_digit < 0)
  {
    // sets 1st position of display digit array to the first value
    digits_to_display[0] = 10;
    temp_display_digit *= -1;
  }

  // sets position 2 of display digit array
  digits_to_display[1] = (temp_display_digit / 100) % 10;
  // sets position 3 of display digit array
  digits_to_display[2] = (temp_display_digit / 10) % 10;
  // sets position 4   of display digit array
  digits_to_display[3] = temp_display_digit % 10;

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
------------------Applies Pulse to Stepper Motor-----------------
---------------------------------------------------------------*/
void apply_pulse( int step, int in1, int in2, int in3, int in4 ) 
   {
   gpio_put(IN1, in1);   
   gpio_put(IN2, in2);
   gpio_put(IN3, in3);
   gpio_put(IN4, in4);
   sleep_us(step);
   }
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/   
   


/* --------------------------------------------------------------
----takes in degrees and outputs proper pulses to apply_pulse----
---------------------------------------------------------------*/
void clock_wise(float degrees)
{
  int pulses_cw;
  pulses_cw = (degrees / 360) * (4096 / 8);
  for(int i = 0; i <= pulses_cw; i++ )
  {
    apply_pulse( wait, 0, 0, 1, 1 );
    apply_pulse( wait, 0, 1, 1, 0 );
    apply_pulse( wait, 1, 1, 0, 0 );
    apply_pulse( wait, 1, 0, 0, 1 );
  }
}
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
----takes in degrees and outputs proper pulses to apply_pulse----
---------------------------------------------------------------*/
void counter_clock_wise(float degrees)
{
  int pulses_ccw;
  pulses_ccw = (degrees / 360) * (4096 / 8);
  for(int i = 0; i <= pulses_ccw; i++ )
  {         
    apply_pulse( wait, 1, 0, 0, 1 );
    apply_pulse( wait, 1, 1, 0, 0 );
    apply_pulse( wait, 0, 1, 1, 0 );
    apply_pulse( wait, 0, 0, 1, 1 );
  }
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
  
  // initialization of variables for turning the motor
  // minimum of random range
  int minimum_degrees = 90;
  // maximum of random range
  int maximum_degrees = 270;
  // variable for sending the random degrees to turn
  int random_degrees;
  // state variable for the direction to turn the motor
  int turn_direction = 0;

  // initialize pins for LED display
  init_pins();
  
  // initialize pins for ULN2003A
  int j = 0;
  for(int j = 0; j < 4; j++)
  {
    gpio_init(in1_4[j]);
    gpio_set_dir(in1_4[j], GPIO_OUT);
  }
    
  // initialize the button pin
  gpio_init(BUTTON);
  gpio_set_dir(BUTTON, GPIO_IN);
  // initialize the in/out functionality for minicom use
  stdio_init_all();

  // loop variable i
  int i = 0;


  /*--------------------------Timer Setups-----------------------*/

  // creates timer interrupt to take an PWM reading in 1000 ms second intervals
  // add_repeating_timer_ms(pwm_read_rate, pwm_timer, NULL, &pwm_reading);
  
  // creates timer interrupt to display a reading in 5 ms second intervals
  add_repeating_timer_ms(5, display_digits, NULL, &my_timer);

  // initialize motor to home position by rotating 180 degrees ccw
  counter_clock_wise(180);


  // this while loop will run repeatedly after compiled and put onto the RP2350
  while(true) // creates an infinite loop
  {

    // waits for button push, and will call the increment() function for the correct
    //number to display
    if (gpio_get(BUTTON) == 0 && button_pressed == 0)
    {
      sleep_ms(3); // debouncing delay
      if (gpio_get(BUTTON) == 0 && button_pressed == 0)
      {
        // sets the button state variable to pressed so it will not increment until depressed again
        button_pressed = 1;
        // generates a random number for sending random degrees to motor
        uint32_t random = get_rand_32();
        // takes the modulo of the random number and the range to turn for random value in range
        random_degrees = random % (maximum_degrees - minimum_degrees + 1);
        // changes turn direction state variable with each button press
        turn_direction = !turn_direction;
        
        // prints to minicom for debugging
        if(turn_direction == 0)
          printf("%d\n", random_degrees);
        if(turn_direction == 1)
          printf("%d\n", random_degrees*-1);
        // if the turn direction is 0, then sends degrees to clock_wise command
        if(turn_direction == 0)
        {
          // sends the number of degrees to turn casted as a float
          clock_wise((float)random_degrees);
          // updates display to the new motor position
          motor_position += random_degrees;
          printf("Motor position: %d\n", motor_position);
        }      

        // if the turn direction is 0, then sends degrees to clock_wise command
        if(turn_direction == 1)
        {
          // sends the number of degrees to turn casted as a float
          counter_clock_wise((float)random_degrees);
          // updates display to the new motor position
          motor_position -= random_degrees;
          printf("Motor position: %d\n", motor_position);
        }
        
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
-----------------------------------------------------------------
---------------------------------------------------------------*/

