#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int counter = 0;
int timer_hook_id = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if(timer < 0 || timer > 2 || freq <= 0 || freq > TIMER_FREQ){
    return 1;
  }
  uint8_t conf;
  if(timer_get_conf(timer, &conf)){return 1;}
  conf = (conf & 0x0F) | TIMER_LSB_MSB;

  switch (timer) {
  case 0:
    conf |= TIMER_SEL0;
    break;
  case 1:
    conf |= TIMER_SEL1;
    break;
  case 2:
    conf |= TIMER_SEL2;
  }

  uint16_t div = TIMER_FREQ / freq;
  uint8_t lsb, msb;
  util_get_LSB(div, &lsb);
  util_get_MSB(div, &msb);

  if(sys_outb(TIMER_CTRL, conf) != 0){
    return 1;
  }
  if(sys_outb(TIMER_0 + timer, lsb) != 0){
    return 1;
  }
  if(sys_outb(TIMER_0 + timer, msb) != 0){
    return 1;
  }
  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    if (bit_no == NULL) {
      return 1;
    }
    *bit_no = BIT(timer_hook_id);
    if(sys_irqsetpolicy(TIMER0_IRQ,IRQ_REENABLE,&timer_hook_id)!= 0){
      return 1;
    }
    return 0;
}

int (timer_unsubscribe_int)() {
  if (sys_irqrmpolicy(&timer_hook_id) != 0) {
    return 1;
  }
  return 0;
}

void (timer_int_handler)() {
  counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if(st == NULL || timer < 0 || timer > 2){
    return 1;
  }
  uint8_t control_word = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if(sys_outb(TIMER_CTRL, control_word) != 0){
    return 1;
  }
  if(util_sys_inb(TIMER_0 + timer, st) != 0){
    return 1;
  }
  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {
union timer_status_field_val conf;
switch (field) {
  case tsf_all:
    conf.byte = st;

    break;
  case tsf_initial:
    conf.in_mode = (st & (BIT(4) | BIT(5))) >> 4;

    if (conf.in_mode == 1) conf.in_mode = LSB_only; 
    else if (conf.in_mode == 2) conf.in_mode = MSB_only; 
    else if (conf.in_mode == 3) conf.in_mode = MSB_after_LSB; 
    else conf.in_mode = INVAL_val; 

    break;
  case tsf_mode:
    conf.count_mode = (st & (BIT(1) | BIT(2) | BIT(3))) >> 1;
    if (conf.count_mode == 6) conf.count_mode = 2;
    else if (conf.count_mode == 7) conf.count_mode = 3;

    break;
  case tsf_base:
    conf.bcd = (st & BIT(0)) ? 1 : 0;

    break;
  default:
    return 1;
}
if(timer_print_config(timer, field, conf) != 0) {
return 1;
}
return 0;
}

