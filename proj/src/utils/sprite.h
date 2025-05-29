#ifndef _SPRITE_H_
#define _SPRITE_H_
#include <lcom/lcf.h>

struct Sprite {
    xpm_image_t img;
    uint32_t *data;
};

#endif

