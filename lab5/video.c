#include "video.h"
#include <lcom/lcf.h>
#include <math.h>

int enable_graphic_mode(uint16_t res) {
  reg86_t r86;
  memset(&r86, 0, sizeof(r86));
  r86.intno = 0x10;
  r86.ah = 0x4F;
  r86.al = 0x02;
  r86.bx = res | BIT(14);
  if (sys_int86(&r86) != 0) {
    printf("[ERROR] sys_int86() failed \n");
    return 1;
  }
  return 0;
}
