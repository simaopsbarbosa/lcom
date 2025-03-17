#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if(timer < 0 || timer > 2 || freq < 19)
    return 1;

  //check timer's actual configuration
  uint8_t controlWord;
  if (timer_get_conf(timer, &controlWord))
    return 1;

  controlWord = (controlWord & 0x0F) | TIMER_LSB_MSB; //specify how initial value of counter should be loaded

  uint16_t counter = timer / freq;
  uint8_t lsb, msb;
  util_get_LSB(counter, &lsb);
  util_get_MSB(counter, &msb);

  //update control word considering chosen timer
  uint8_t chosenTimer;
  switch(timer) {
    case 0:
      chosenTimer = TIMER_SEL0;
      break;
    case 1:
      chosenTimer = TIMER_SEL1;
      break;
    case 2:
      chosenTimer = TIMER_SEL2;
      break;
    default:
      return 1;
  }  ////////////////////////////////Understand this part

  return 1;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_unsubscribe_int)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

void (timer_int_handler)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);
}

//retrieves current configuration of a timer
int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if(timer < 0 || timer > 2 || st == NULL)
    return 1;

  uint8_t read_back_command = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if(sys_outb(TIMER_CTRL, read_back_command) != OK) //sending read back command to control register
    return 1;

  if(util_sys_inb(TIMER_0 + timer, st) != OK) //reads status byte from timer
    return 1;


  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {
  union timer_status_field_val conf;

  
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}
