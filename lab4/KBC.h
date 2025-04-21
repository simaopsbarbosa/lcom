#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_
#include <lcom/lcf.h>
#include "i8042.h"

// DELAY & ATTEMPTS
#define KBC_DELAY 20000
#define KBC_ATTEMPTS 20

#define KBC_READ_COMMAND 0x20
#define KBC_WRITE_COMMAND 0x60
#define KBC_SELF_TEST 0xAA
#define KBC_CHECK_KBD 0xAB
#define KBC_DISABLE_KBD 0xAD
#define KBC_ENABLE_KBD 0xAE
#define KBC_ENABLE_MOUSE_STREAM 0xD4

int (kbc_read_status)(uint8_t *status);

int (kbc_read_out_buf)(uint8_t status, uint8_t *output, uint8_t mouse);

int (kbc_read_command)(uint8_t *cmd, uint8_t mouse);

int (kbc_write_command)(uint8_t write_cmd,uint8_t cmd_byte);

// Aux functions
int (kbc_issue_command)(uint8_t cmd);

int (kbc_output_handler)(uint8_t *output, uint8_t mouse);

#endif
