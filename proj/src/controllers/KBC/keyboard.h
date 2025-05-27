#ifndef _LCOM_KEYBOARD_H_
#define _LCOM_KEYBOARD_H_

#include "KBC.h"
#include "i8042.h"
#include <lcom/lcf.h>
#include <minix/sysutil.h>

void(kbc_ih)();
int keyboard_subscribe_interrupts(uint8_t *bit_no);
int keyboard_unsubscribe_interrupts();
int keyboard_restore();
char scancode_to_char(uint8_t scancode);

#endif /* _LCOM_KEYBOARD_H_ */
