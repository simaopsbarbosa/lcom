#ifndef _LCOM_KEYBOARD_H_
#define _LCOM_KEYBOARD_H_

#include <lcom/lcf.h>
#include <minix/sysutil.h>
#include "KBC.h"
#include "i8042.h"

void (kbc_ih)();
int keyboard_subscribe_interrupts(uint8_t *bit_no);
int keyboard_unsubscribe_interrupts();
int keyboard_restore();


#endif /* _LCOM_KEYBOARD_H_ */

