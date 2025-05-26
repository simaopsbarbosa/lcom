#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>
#include <minix/sysutil.h>

#include "KBC.h"
#include "i8042.h"


void(mouse_ih)();
int mouse_subscribe_int(uint8_t *bit_no);
int mouse_unsubscribe_int();
int mouse_write_command(uint8_t command);
void mouse_sync();
void generate_packet();
extern int cursor_x;
extern int cursor_y;
extern char last_mouse_button[32];


#endif
