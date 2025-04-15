#ifndef _LCOM_KBD_H_
#define _LCOM_KBD_H_

#include <lcom/lcf.h>
#include <stdint.h>


#include "KBC.h"
#include "i8042.h"


int (kbd_subscribe_int)(uint8_t *bit_no);

int (kbd_unsubscribe_int)();

int (kbd_enable_interrupts)();

void (kbd_ih)();

#endif
