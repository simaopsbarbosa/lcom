#include <lcom/lcf.h>

#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  if (lsb == NULL) {
    return 1;
  }
  *lsb = (uint8_t) val; //lsb takes least significant 8 bit the values from val

  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  if (msb == NULL) {
    return 1;
  }
  *msb = (uint8_t) (val >> 8); //msb takes most significant 8 bit the values from val
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 0;
}

//used as an interface for sys_inb and LCOM needed bits
int (util_sys_inb)(int port, uint8_t *value) { 
  if (value == NULL) {
    return 1;
  }
  uint32_t val;
  int ret = sys_inb(port, &val); //val takes value from port
  *value = (uint8_t) val; //'value' takes the value from val
  return ret;
}

//split internal value if LSB and MSG

int util_get_LSB(unint16_t val, uint8_t *lsb) {
  if (lsb == NULL) { //pointer should be valid
    return 1;
  }
  *lsb = (uint8_t) val; //lsb takes least significant 8 bit the values from val
  return 0;
}

int util_get_MSB(unint16_t val, uint8_t *msb) {
  if (msb == NULL) { //pointer should be valid
    return 1;
  }
  *msb = (uint8_t) (val >> 8); //shift bits and msb takes most significant 8 bit the values from val
  return 0;
}
