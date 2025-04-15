#include <stdint.h>
#include <lcom/lcf.h>



uint32_t sys_inb_count = 0;

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  if (lsb == NULL){return 1;}
  *lsb = 0xFF & val;
  return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  if (msb == NULL){return 1;}
  *msb = 0xFF & (val >> 8);
  return 0;
}

int (util_sys_inb)(int port, uint8_t *value) {
  uint32_t aux_val32;
  #define LAB3_EXVLUSION_STATEMENT
  sys_inb(port, &aux_val32);
  #ifdef LAB3_EXVLUSION_STATEMENT
  sys_inb_count++;
  #endif
  *value = (uint8_t) aux_val32;
  return 0;
}
