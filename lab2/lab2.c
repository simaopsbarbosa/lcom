#include <lcom/lcf.h>
#include <lcom/lab2.h>

#include <stdbool.h>
#include <stdint.h>


int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab2/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab2/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

//read and display configuration of a specified timer
int(timer_test_read_config)(uint8_t timer, enum timer_status_field field) {
  uint8_t configuration;
  if (timer_get_conf(timer, &configuration)) //fills config
    return 1;
  if (timer_display_conf(timer, configuration, field)) //displays config
    return 1;
  return 0;
  

  printf("%s Already implemented. TEST_READ_CONFIG\n", __func__);

  return 1;
}

//sets the frequency of a timer
int(timer_test_time_base)(uint8_t timer, uint32_t freq) { 
  if (freq < 19 || timer > 2) //checks if freq is valid (min freq is 19)
    return 1;
  if (timer_set_frequency(timer, freq)) //sets frequency
    return 1;

  printf("%s Already implemented TEST_TIME_BASE\n", __func__);

  return 1;
}

//handle timer interrupts
int(timer_test_int)(uint8_t time) {
  //Use a function like timer_subscribe_int to subscribe to timer interrupts and get a notification on each timer tick.
  //Use a function like driver_receive to wait for and handle interrupts.
  //Use a function like timer_unsubscribe_int to unsubscribe from timer interrupts once the specified duration has elapsed.
  
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}
