#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include "i8254.h"
#define TIMER_IRQ 0;
int timer_hook_id = 0; //alwats needs to be declared as int global variable

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if(timer < 0 || timer > 2 || freq < 19)
    return 1;

  //check timer's actual configuration
  uint8_t controlWord;
  if (timer_get_conf(timer, &controlWord))
    return 1;

  //specify how initial value of counter should be loaded
  controlWord = (controlWord & 0x0F) | TIMER_LSB_MSB; //clear upper 4 bits and set bits 4 and 5 to specify that both LSB and MSB should be loaded

  uint16_t counter = timer / freq; //calculate counter value needed to achieve desired frequency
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
  }
  return 1;
}

//subscribe interrupts
int (timer_subscribe_int)(uint8_t *bit_no) {
    if(bit_no == NULL) //pointer needs to be valid
      return 1;
    *bit_no = BIT(timer_hook_id); //bit_no will be the bit of the hook_id (construct mask)

    return sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &timer_hook_id); //subscribes a notification on every interrupt
  return 1;
}

int (timer_unsubscribe_int)() {
  return sys_irqrmpolicy(&timer_hook_id); //unsubscribes a previous subscription (interrupts)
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

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {

  union timer_status_field_val data;

  switch (field) {

    case tsf_all: 
      data.byte = st; //extracts the entire status byte
      break;

    case tsf_initial:                                       
      st = (st >> 4) & 0x03; //extracts bit 4 and 5 for initialization

      if (st == 1) data.in_mode = LSB_only;
      else if (st == 2) data.in_mode = MSB_only;
      else if (st == 3) data.in_mode = MSB_after_LSB;
      else data.in_mode = INVAL_val;
      
      break;

    case tsf_mode:
      st = (st >> 1) & 0x07; //extracts bits 1,2 and 3 for operating mode

      if(st == 6) data.count_mode = 2; //mode 2 is represented by 6 in status byte
      else if(st == 7) data.count_mode = 3; //mode 3 is represented by 7 in status byte
      else data.count_mode = st; //other modes are directly represented

      break;
    
    case tsf_base:
      data.bcd = st & TIMER_BCD; //extract bit 0 for counting base (binary or BCD)
      break;        

    default:
      return 1;
  }
  
  //print configuration
  if (timer_print_config(timer, field, data) != 0) return 1;
  return 0;
}
