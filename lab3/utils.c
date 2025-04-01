#include <lcom/lcf.h>

#include <stdint.h>

#ifdef LAB3
uint32_t counter_KBC = 0;
#endif

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  *lsb = (uint8_t) val;
  return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  *msb = (uint8_t) (val >> 8);
  return 0;
}

// for using sys_inb with uint8_t instead of uint32_t
int (util_sys_inb)(int port, uint8_t *value) {

  uint32_t aux;
  int ret = sys_inb(port, &aux);
  #ifdef LAB3
  counter_KBC++;
  #endif
  *value = (uint8_t) aux;

  return ret;
}
