/* --------------------------------------------------------------
---------------------------Directives----------------------------
---------------------------------------------------------------*/
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"
#include "hardware/i2c.h"
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
----------------------Timer Data Structures----------------------
---------------------------------------------------------------*/

// creates a repeating timer data structure
struct repeating_timer my_timer;
// creates a repeating time for ADC reads
struct repeating_timer gyro_reading;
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
#define I2C_PORT  i2c0
#define MPU_ADDX  0x68
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/




/* --------------------------------------------------------------
-----------------------MPU-6050 Values --------------------------
---------------------------------------------------------------*/
// Make defines for MPU-6050 register addresses.
#define REG_PWR_MGMT_1	 0x6B
#define REG_ACCEL_CONFIG 0x1C
#define REG_GYRO_CONFIG  0x1B
#define REG_SMPLRT_DIV   0x19
#define REG_ACCEL_XOUT_H 0x3B
#define WHO_AM_I_REG     0x75

// Configuration values
#define ACCEL_CONFIG_VALUE 0x00
#define GYRO_CONFIG_VALUE  0x00
#define SAMPLE_RATE_DIV    0x0

// Variables for G calculations
float x_axis_Gs = 0.0;
// variable for displaying the Gs on the LED
int display_Gs = 1234;
// array for getting the reading from the accelerometer
int16_t accel[3];
// temporary digit for displaying negative values
int temp_display_digit = 0;
// value for keeping moving average on x_axis_Gs for stable PWM output
float average_Gs = 0;
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/




/* --------------------------------------------------------------
-------------------------Global Arrays---------------------------
---------------------------------------------------------------*/
// LED display pins array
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
unsigned int counter = 0;
// anode pin variable for calling the display_digit() function
int anode_dig_pin;
// switch direction for current
int switch_direction = 0;
// display variable for showing RPMs on the LED
int display_percent = 0;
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
int frequency = 15000;
// variable for calculating wrap in PWM setup
int wrap = 0;
// set initial number of high cycles (duty cycle count)
float duty_cycle = 0.50;
// level (number of high signlals for PWM)
int level;
// variable for calculating the motor RPMs
int pwm_count = 0;
// variable for setting PWM reading interval length
const int gyro_read_rate = 500;
// declares freq_slice globally for usage in both the initialization then the timer reading
int freq_slice;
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
      
    // turns on decimal point on first display digit
    if(anode == 0)
    {
      gpio_put(DP, 0);
    }
    // turns off decimal point on second, third and fourth display digit
    if(anode != 0)
    {
      gpio_put(DP, 1);
    }
      
  }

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
  temp_display_digit = display_Gs;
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
------------------------MPU-6050 Reset------------------------
---------------------------------------------------------------*/
void mpu6050_reset() {
  // creates an array for the 0x6B register address and the two bytes to write to it
  uint8_t reset[] = {REG_PWR_MGMT_1, 0x80};
  // writes 0x80 to the 0x6B register (reset the register)
  i2c_write_blocking( I2C_PORT, MPU_ADDX, reset, 2, false );
  // sleep delay for transfer to complete
  sleep_ms(25);
  }
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
------------------------MPU-6050 Configuration------------------------
---------------------------------------------------------------*/
void mpu6050_config() {
   // Set accelerometer range
   uint8_t accel_config[] = {REG_ACCEL_CONFIG, ACCEL_CONFIG_VALUE};
   // writes the 0x80 to the 0x1C register on the MPU-6050
   i2c_write_blocking( I2C_PORT, MPU_ADDX, accel_config, 2, false );
}
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
------------------------MPU-6050 Reading------------------------
---------------------------------------------------------------*/
// deleted  int16_t gyro[3], int16_t *temp  to save current and power
float mpu6050_read_raw( int16_t accel[3])
  {
  // creates two-byte array for storing data from accelerometer
  uint8_t buffer[2];
  // stores 0x3B (x-axis accelerometer) to reg variable to use as pointer
  uint8_t reg = REG_ACCEL_XOUT_H;
  // writes 0x3B to the 0x68 register
  i2c_write_blocking( I2C_PORT, MPU_ADDX, &reg, 1, true );
  // reads the values from the 0x68 register (accelerometer values)
  i2c_read_blocking( I2C_PORT, MPU_ADDX, buffer, 2, false );
  // shifts  the data from the buffer array into the 16-bit, first address of the accelerometer
  // for casting to float
  accel[0] = (buffer[0] << 8) | buffer[1];
  // casts data to float and converts it for the +-2g sensitivity LSB/g
  x_axis_Gs = (float)accel[0] / (16384);
  // returns the x-axis Gs read by the accelerometer to the calling function
  return x_axis_Gs;
}
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/





/* --------------------------------------------------------------
------------------------MPU-6050 Timer------------------------
---------------------------------------------------------------*/
// deleted  int16_t gyro[3], int16_t *temp  to save current and power
bool gyro_timer(struct repeating_timer *t)
{
  // calls the function to read the accelerometer
  mpu6050_read_raw(accel);
  // converts the float value in Gs to display Gs for the display
  // function which runs on timer interrupt
  display_Gs = (int)(x_axis_Gs * 1000);
  // prints the float value to mincom for debugging
  printf("%f x_axis_Gs\n", x_axis_Gs);
  // prints the int value to mincom for debugging
  printf("%d display_Gs\n", display_Gs);
  
  // keeps an adjustable moving average for stable PWM output
  average_Gs = .65 * average_Gs + .35 * x_axis_Gs;
  // sets high level for the desired PRR 
  level = average_Gs * (wrap + 1);
  // prints the average to minicom for comparison for debugging
  printf("%f average_Gs\n", average_Gs);
  // prints the level to mincom for debugging
  printf("%d level\n", level);

  // sets the duty cycle for positive level values (clockwise)
  if(level >= 0)
  {
    // sends level PWM high pulses through channel A (GPIO0)
    pwm_set_chan_level(slice_number, PWM_CHAN_A, level);
    // sends 0 PWM high pulses through channel B (GPIO1)
    pwm_set_chan_level(slice_number, PWM_CHAN_B, 0);
  }
  // sets the duty cycle for negative level values (counterclockwise)
  if(level < 0)
  {
    // sends level PWM high pulses through channel A (GPIO0)
    // multipled by negative 1 to keep the magnitude as the quantity of high values
    pwm_set_chan_level(slice_number, PWM_CHAN_B, level*-1);
    // sends 0 PWM high pulses through channel A (GPIO0)
    pwm_set_chan_level(slice_number, PWM_CHAN_A, 0);
  }
  
  return true;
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
  
  // Initialize I2C port
  i2c_init( I2C_PORT, 400 * 1000 );
  // sets GPIO8 to I2C SDA (data pin)
  gpio_set_function(8, GPIO_FUNC_I2C );
  // sets GPIO9 to I2C SCL (clock pin)
  gpio_set_function(9, GPIO_FUNC_I2C );
  // turns on pullup (MPU wouldn't respond without this)
  gpio_pull_up(8);
  // turns on pullup (MPU wouldn't respond without this)
  gpio_pull_up(9);

  // reset MPU-6050
  mpu6050_reset();
  // configure MPU-6050
  mpu6050_config();


  /*-----------------------------PWM Setup-----------------------*/
  // sets GPIO 0 and 1 to PWM
  gpio_set_function(0, GPIO_FUNC_PWM);
  
  // set the variable to the PWM slice on GPIO 0
  uint slice_num = pwm_gpio_to_slice_num(0);
  // sets global variable slice_number to slice_num for calls outside of main
  slice_number = slice_num;
  // calculates the wrap from the desired frequency variable
  wrap = internal_clock_frequency / frequency;
  // subtract 1 because 0 is included
  pwm_set_wrap(slice_num, wrap-1);

  // set point, i.e. duty cycle
  pwm_set_chan_level(slice_num, PWM_CHAN_A, 500); // initialize to 0 to start

  // turns on the PWM signal
  pwm_set_enabled(slice_num, true);
  
  
  
  
  
  /*--------------------------Timer Setups-----------------------*/

  // creates timer interrupt to take an MPU6050 reading in 500 ms second intervals
  // add_repeating_timer_ms(gyro_read_rate, gyro_timer, NULL, &gyro_reading);
  
  // creates timer interrupt to display a reading in 5 ms second intervals
  add_repeating_timer_ms(5, display_digits, NULL, &my_timer);
  
  

  // this while loop will run repeatedly after compiled and put onto the RP2350
  while(true) // creates an infinite loop
  {


    //TODO Change the timer to 2000 ms. Set the level after reading accelerometer
    // If this works, make a range from 1250 - 250, then multiply by the ratio of the
    // accelerometer, then add that to the min value of the range, 250, and set as the level
    // for the display value, multiply the same ratio by 180, and add to -90 to get the -90 to 90 display angle
    // Start the PWM module running    
    pwm_set_enabled(slice_num, true);    
    // SG90 in kit is counterfiet.  0 = .5ms, 180 = 1.5ms
    pwm_set_chan_level(slice_num, PWM_CHAN_A, 250);       
    sleep_ms(2000);       
    pwm_set_chan_level(slice_num, PWM_CHAN_A, 1250);       
    sleep_ms(2000);    

 
  } // end of while

    return 0;
} // end of main
/* --------------------------------------------------------------
-----------------------------------------------------------------
---------------------------------------------------------------*/
