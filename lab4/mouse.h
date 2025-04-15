#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include "KBC.h"
#include "i8042.h"

#define MOUSE_IQR = 12

typedef struct {
    int x;
    int y; 
} MousePos;

typedef struct {
    uint8_t byte1;
    uint8_t byte2;
    uint8_t byte3;
    bool synch_complete;
} MouseData;

int (mouse_subscribe_int)(uint8_t *bit_no);

int (mouse_unsubscribe_int)();

int (mouse_update_pos)();

void (mouse_ih)();

void (mouse_synch_packets)(uint8_t byte);

void (mouse_handle_byte)(uint8_t byte);

#endif