#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#define KEYBOARD_IRQ    1      // must be different for every io device
#define WAIT_KBC        20000  // microseconds
#define ATTEMPS         10     

#define KBC_STATUS_REG  0x64
#define KBC_OUT_CMD     0x60   
#define KBC_READ_CMD    0x20   // returns command byte

#define ESC_KEY         0x81
#define MAKE_CODE       BIT(7) // 10000000
#define TWO_BYTES       0xE0   // 11100000
#define ENABLE_INT      BIT(0) // 00000001

#endif /* _LCOM_I8042_H_ */
