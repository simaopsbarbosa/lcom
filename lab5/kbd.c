#include "kbd.h"

int kbd_hook_id = 1;
uint8_t scancode;


int (kbd_subscribe_int)(uint8_t *bit_no) {
    if (bit_no == NULL) {
      return 1;
    }
    *bit_no = BIT(kbd_hook_id);
    if(sys_irqsetpolicy(KBD_IRQ,IRQ_REENABLE|IRQ_EXCLUSIVE,&kbd_hook_id)!= 0){
      return 1;
    }
    return 0;
}

int (kbd_unsubscribe_int)() {
  if (sys_irqrmpolicy(&kbd_hook_id) != 0) {
    return 1;
  }
  return 0;
}

int (kbd_enable_interrupts)(){
  uint8_t cmd;
  if(kbc_read_command(&cmd) != 0){
    printf("Error : enables interrupts read command.");
    return 1;
  }
  cmd |= BIT(0);
  if(kbc_write_command(cmd) != 0){
    printf("Error : enables interrupts write command.");
    return 1;
  }
  return 0;
}

void (kbd_ih)(){
  kbc_output_handler(&scancode);
}
