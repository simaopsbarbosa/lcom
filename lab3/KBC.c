#include "KBC.h"

int (KBC_read_status)(uint8_t* status) {
  return util_sys_inb(KBC_STATUS_REG, status);
}

int (KBC_read_output)(uint8_t port, uint8_t *output, uint8_t mouse) {
  uint8_t status;
  uint8_t attemps = MAX_ATTEMPS;

  while (attemps) {
    
    if (KBC_read_status(&status) != 0) {
      printf("[ERROR] Status not available");
      return 1;
    }
    
    if ((status & BIT(0)) != 0) {

      if (util_sys_inb(port, output) != 0) {
        printf("[ERROR] Could not read output\n");
        return 1;
      }

      if((status & BIT(7)) != 0){
        printf("[ERROR] Parity error\n");
        return 1;
      }
      if((status & BIT(6)) != 0){
          printf("[ERROR] Timeout error\n");
          return 1;
      }
      if (mouse && !(status & BIT(5))) {
          printf("[ERROR] Mouse output not found\n");
          return 1;
      } 
      if (!mouse && (status & BIT(5))) {
          printf("[ERROR] Keyboard output not found\n");
          return 1;
      } 
      return 0;
    }

    tickdelay(micros_to_ticks(WAIT_KBC));
    attemps--;
  }

  return 1; // no success after MAX_ATTEMPS attempts
}

int (KBC_write_command)(uint8_t port, uint8_t commandByte) {
  uint8_t status;
  uint8_t attemps = MAX_ATTEMPS;

  while (attemps) {

    if (KBC_read_status(&status) != 0) {
      printf("[ERROR] Status not available");
      return 1;
    }

    if ((status & FULL_IN_BUFFER) == 0) { // if buffer is full we shouldn't write
        if(sys_outb(port, commandByte) != 0){
            printf("[ERROR] Could not write commandByte\n");
            return 1;
        }
        return 0;
    }

    tickdelay(micros_to_ticks(WAIT_KBC));
    attemps--;
  }

  return 1; // no success after MAX_ATTEMPS attempts
}
