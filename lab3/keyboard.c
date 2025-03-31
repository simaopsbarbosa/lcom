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

void kbc_ih(){
  if (read_kbc_output(KBC_OUT_CMD, &scancode, 0) != 0) printf("Error reading scancode\n");
}

int (keyboard_restore)(){
  uint8_t commandByte;

  if (write_kbc_command(KBC_IN_CMD, KBC_READ_CMD) != 0) return 1; //write command to KBC command register
  if (read_kbc_output(KBC_OUT_CMD, &commandByte, 0) != 0) return 1; //read command from KBC output buffer

  commandByte = commandByte | ENABLE_INT; //set bit 0 of commandByte to 1

  if(write_kbc_command(KBC_IN_CMD, KBC_WRITE_CMD) != 0) return 1; //write command to KBC command register
  if(write_kbc_command(KBC_WRITE_CMD, commandByte) != 0) return 1; //write commandByte to KBC output buffer
}

void (kbc_ih)() {
  uint8_t status;
  uint8_t data;

  if(sys_inb(STAT_REG, &status) != 0) return; //read status register

  if(status & OBF) { //check if output buffer is full
      if(sys_inb(OUT_BUF, &data) != 0) return; //read data from output buffer
      if((status & (PAR_ERR | TO_ERR)) == 0) { //check if there was no error
          if(data == TWO_BYTES) { //check if scancode has two bytes
              scancode = TWO_BYTES;
          }
          else {
              scancode = data;
          }
      }
  }
}
