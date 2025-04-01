#include "keyboard.h"

uint8_t scancode = 0;
int keyboard_hook_id = 1;

int (keyboard_subscribe_interrupts)(uint8_t *bit_no) {
    if (bit_no == NULL) return 1;
    *bit_no = BIT(keyboard_hook_id);
    return sys_irqsetpolicy(IRQ_KEYBOARD, IRQ_REENABLE | IRQ_EXCLUSIVE, &keyboard_hook_id);
}

int (keyboard_unsubscribe_interrupts)() {
    return sys_irqrmpolicy(&keyboard_hook_id);
}

void (kbc_ih)() {
  if ((KBC_read_output)(KBC_OUT_CMD, &scancode, 0) != 0) {
    printf("[ERROR] Could not read scancode.\n");
  }
}

