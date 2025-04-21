#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "KBC.h"
#include "i8042.h"

#define MOUSE_IQR = 12

int (mouse_subscribe_int)(uint8_t *bit_no);

int (mouse_unsubscribe_int)();

int (mouse_update_pos)();

void (mouse_synch_packets)();

void (mouse_fill_packet)();

int (mouse_write)(uint8_t command);

void (mouse_ih)();

#endif
