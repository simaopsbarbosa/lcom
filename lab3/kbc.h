#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

#include <lcom/lcf.h>
#include <minix/sysutil.h>
#include <i8042.h>

int (read_kbc_status)(uint8_t *status);

int (read_kbc_output)(uint8_t port, uint8_t *output, uint8_t mouse);

int (write_kbc_command)(uint8_t port, uint8_t commandByte);



#endif