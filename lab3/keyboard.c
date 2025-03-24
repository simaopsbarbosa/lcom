#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include "i8254.h"
#include "i8042.h"

int keyboard_irq = 1;


int (keyboard_subscribe_int)(uint8_t *bit_no) {
    if(bit_no == NULL) //pointer needs to be valid
      return 1;
    *bit_no = BIT(keyboard_irq); //bit_no will be the bit of the hook_id (construct mask)
  
    return sys_irqsetpolicy(KBC_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &keyboard_irq); //subscribes a notification on every interrupt
  return 1;
}

int (keyboard_unsubscribe_int)() {
    if (sys_irqrmpolicy(&keyboard_irq) != 0) return 1; //unsubscribes a previous subscription (interrupts)
    return 0;
  }