#ifndef _VBE_H
#define _VBE_H

#define VBE_SET_GRAPHICS_MODE 0x4F02
#define VBE_SET_TEXT_MODE 0x0003
#define VBE_LINEAR_BUFFER BIT(14)

#define DIRECT_COLOR 0x06
#define INDEXED_COLOR 0x105

#define VBE_1024x768_INDEXED 0x105 //8 bits per pixel total
#define VBE_640x480_DC 0x110 // 15 ((1:) 5 , 5 , 5)
#define VBE_800x600_DC 0x115 // 24 (8 : 8 : 8)
#define VBE_1280x1024 0x11A // 16 (5 , 6 , 5)
#define VBE_1152x864 0x14c // 32 ((8:) 8 , 8 , 8)


#endif
