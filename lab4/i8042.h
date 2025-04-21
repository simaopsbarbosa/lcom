#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>


#define KBD_IRQ 1
#define MOUSE_IRQ 12
#define KBC_OUT_BUF_REG 0x60
#define KBC_ARG_REG 0x60

// Auxiliary
#define ESC_BREAK_CODE 0x81
#define ESC_MAKE_CODE 0x01
#define TWO_BYTE_CODE 0xE0

// Status Register
#define KBC_STAT_REG 0x64

#define PARITY_ERROR BIT(7)
#define TIMEOUT_ERROR BIT(6)
#define OUT_BUF_FULL BIT(0)
#define IN_BUF_FULL BIT(1)
#define INH_FLAG BIT(4)
#define IS_MOUSE_DATA BIT(5)

#define MOUSE_LB            BIT(0)
#define MOUSE_RB            BIT(1)
#define MOUSE_MB            BIT(2)
#define FIRST_BYTE          BIT(3)
#define MOUSE_X_SIGNAL      BIT(4)
#define MOUSE_Y_SIGNAL      BIT(5)
#define MOUSE_X_OVERFLOW    BIT(6)
#define MOUSE_Y_OVERFLOW    BIT(7)
#define DISABLE_DATA_REPORT 0xF5
#define ENABLE_DATA_REPORT  0xF4
#define ENABLE_STREAM_MODE  0xEA
#define MOUSE_READ_DATA     0xEB
#define WRITE_BYTE_MOUSE    0xD4

#define ACK 0xFA    
#define NACK 0xFE



#endif
