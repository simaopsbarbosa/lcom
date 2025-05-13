#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

// general
#define KEYBOARD_IRQ 1 // must be different for every io device
#define MOUSE_IRQ 12   // "On the PC, the mouse controller raises IRQ line 12."
#define WAIT_KBC 20000 // microseconds
#define ATTEMPTS 10

// KBC
#define KBC_IN_CMD 0x64   // and status register
#define KBC_OUT_CMD 0x60  // and write command
#define KBC_READ_CMD 0x20 // returns command byte

// keyboard
#define ESC_KEY 0x81
#define MAKE_CODE BIT(7)  // 10000000
#define TWO_BYTES 0xE0    // 11100000
#define ENABLE_INT BIT(0) // 00000001

#endif /* _LCOM_I8042_H_ */
