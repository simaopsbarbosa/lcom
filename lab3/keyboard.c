#include "keyboard.h"

uint8_t scancode = 0;
int keyboard_hook_id = 1;

// interrupt handler for keyboard
void(kbc_ih)() {
  if ((KBC_read_output)(KBC_OUT_CMD, &scancode, 0) != 0) {
    printf("[ERROR] could not read scancode\n");
  }
}

int keyboard_subscribe_interrupts(uint8_t *bit_no) {
  if (bit_no == NULL)
    return 1;                      // check for null pointer
  *bit_no = BIT(keyboard_hook_id); // set bit_no with hook id bit
  return sys_irqsetpolicy(KEYBOARD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE,
                          &keyboard_hook_id); // set irq policy
}

int keyboard_unsubscribe_interrupts() {
  return sys_irqrmpolicy(&keyboard_hook_id); // remove irq policy
}

int keyboard_restore() {
  uint8_t commandByte;

  // read the current command byte from the keyboard controller
  if (KBC_write_command(KBC_STATUS_REG, KBC_READ_CMD) != 0)
    return 1;

  // retrieve the command byte from the output buffer
  if (KBC_read_output(KBC_OUT_CMD, &commandByte, 0) != 0)
    return 1;

  // enable keyboard interrupts by setting the appropriate bit
  commandByte = commandByte | ENABLE_INT;

  // prepare to write the modified command byte back to the controller
  if (KBC_write_command(KBC_STATUS_REG, KBC_OUT_CMD) != 0)
    return 1;

  // write the modified command byte to the controller
  if (KBC_write_command(KBC_OUT_CMD, commandByte) != 0)
    return 1;

  return 0;
}
