#include <lcom/lcf.h>

#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

// for using sys_inb with uint8_t instead of uint32_t
int (util_sys_inb)(int port, uint8_t *value) {

  uint32_t aux;
  int ret = sys_inb(port, &aux);
  *value = (uint8_t) aux;

  return ret;
}
