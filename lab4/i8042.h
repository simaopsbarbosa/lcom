#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

// general
#define KEYBOARD_IRQ              1      // must be different for every io device
#define MOUSE_IRQ                 12     // "On the PC, the mouse controller raises IRQ line 12."
#define WAIT_KBC                  20000  // microseconds
#define ATTEMPTS                  10     
  
// KBC      
#define KBC_IN_CMD                0x64   // and status register
#define KBC_OUT_CMD               0x60   // and write command
#define KBC_READ_CMD              0x20   // returns command byte
  
// keyboard     
#define ESC_KEY                   0x81
#define MAKE_CODE                 BIT(7) // 10000000
#define TWO_BYTES                 0xE0   // 11100000
#define ENABLE_INT                BIT(0) // 00000001

// mouse
#define MOUSE_LB                  BIT(0)
#define MOUSE_RB                  BIT(1)
#define MOUSE_MB                  BIT(2)
#define IS_FIRST_BYTE             BIT(3)
#define MOUSE_X_SIGNAL            BIT(4)
#define MOUSE_Y_SIGNAL            BIT(5)
#define MOUSE_X_OVERFLOW          BIT(6)
#define MOUSE_Y_OVERFLOW          BIT(7)
#define MOUSE_READ_DATA           0xEB
#define MOUSE_WRITE_BYTE          0xD4
#define ACKNOWLEDGMENT            0xFA    
#define MOUSE_DISABLE_DATA_REPORT 0xF5
#define MOUSE_ENABLE_DATA_REPORT  0xF4
#define MOUSE_ENABLE_STREAM_MODE  0xEA

#endif /* _LCOM_I8042_H_ */
