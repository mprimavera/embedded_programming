void main() {
 // Assign GPIO0 to be allocated to PWM
 gpio_set_function(0, GPIO_FUNC_PWM);
 // Determine the PWM slice that is assigned to GPIO
 uint slice_num = pwm_gpio_to_slice_num(0);
 // Set the repitition rate to 20ms. pwm_set_clkdiv(slice_num, 250);
 pwm_set_wrap(slice_num, 10000);
 // Pulse width is about 500 counts per ms.    
pwm_set_chan_level(slice_num, PWM_CHAN_A, 500);
 // Start the PWM module running    
while(true) {
 pwm_set_enabled(slice_num, true);    
// SG90 in kit is counterfiet.  0 = .5ms, 180 = 1.5ms
 pwm_set_chan_level(slice_num, PWM_CHAN_A, 250);       
sleep_ms(2000);       
pwm_set_chan_level(slice_num, PWM_CHAN_A, 1250);       
sleep_ms(2000);    
}
 }
