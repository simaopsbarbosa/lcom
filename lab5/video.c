#include "video.h"
#include <lcom/lcf.h>
#include <math.h>

vbe_mode_info_t mode_info;
uint8_t *frame_buffer;

int enable_graphic_mode(uint16_t res) {
  reg86_t r86;
  memset(&r86, 0, sizeof(r86));
  r86.intno = 0x10;
  r86.ah = 0x4F;
  r86.al = 0x02;
  r86.bx = res | BIT(14);
  if (sys_int86(&r86) != 0) {
    printf("[ERROR] sys_int86() failed \n");
    return 1;
  }
  return 0;
}

// read 4.2 - Mapping Video RAM in a Process's Address Space
int get_frame_buffer(uint16_t mode) {
  memset(&mode_info, 0, sizeof(mode_info)); // clear the structure
  if (vbe_get_mode_info(mode, &mode_info)) {
    return 1;
  };

  struct minix_mem_range phys_addr;
  phys_addr.mr_base = mode_info.PhysBasePtr;
  uint32_t frame_size =
      mode_info.XResolution * mode_info.YResolution * (mode_info.BitsPerPixel + 7) >> 3;
  phys_addr.mr_limit = phys_addr.mr_base + frame_size;

  if (sys_privctl(SELF, SYS_PRIV_ADD_MEM, &phys_addr)) {
    printf("[ERROR] sys_privctl() failed \n");
    return 1;
  }

  frame_buffer = vm_map_phys(SELF, (void *)phys_addr.mr_base, frame_size);
  if (frame_buffer == NULL) {
    printf("[ERROR] failed to allocate virtual memory : frame buffer is empty \n");
    return 1;
  }

  return 0;
}

uint32_t get_normalized_color(uint32_t color) {
  uint32_t res;

  if (mode_info.BitsPerPixel == 32) {
    res = color;
  } else {
    // this mask ensures that the color value doesn't contain 
    // bits beyond what the current video mode can display
    res = color & (BIT(mode_info.BitsPerPixel) - 1);
  }
  return res;
}

int vg_draw_pixel(uint16_t x, uint16_t y, uint32_t color) {
  if (x >= mode_info.XResolution) {
    printf("[ERROR] vg_draw_pixel() failed : x is out of bounds \n");
    return 1;
  }
  if (y >= mode_info.YResolution) {
    printf("[ERROR] vg_draw_pixel() failed : y is out of bounds \n");
    return 1;
  }

  uint16_t bytes_per_pixel = (mode_info.BitsPerPixel + 7) >> 3;
  uint32_t index = (mode_info.XResolution * y + x) * bytes_per_pixel;

  if (memcpy(&frame_buffer[index], &color, bytes_per_pixel) == NULL) {
    printf("[ERROR] vg_draw_pixel() failed : memcpy() null \n");
    return 1;
  };

  return 0;
}

int(vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
  if (x >= mode_info.XResolution) {
    printf("[ERROR] video_draw_hline() failed : x is out of bounds \n");
    return 1;
  }
  if (y >= mode_info.YResolution) {
    printf("[ERROR] video_draw_hline() failed : y is out of bounds \n");
    return 1;
  }
  if (len == 0) {
    printf("[ERROR] video_draw_hline() failed : length is zero \n");
    return 1;
  }

  for (uint16_t i = x; i < x + len; i++) {
    if (vg_draw_pixel(i, y, color)) {
      printf("[ERROR] video_draw_hline() failed : vg_draw_pixel() failed \n");
      return 1;
    }
  }

  return 0;
}

int(vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
  if (x >= mode_info.XResolution) {
    printf("[ERROR] video_draw_rectangle() failed : x is out of bounds \n");
    return 1;
  }
  if (y >= mode_info.YResolution) {
    printf("[ERROR] video_draw_rectangle() failed : y is out of bounds \n");
    return 1;
  }
  if (width == 0 || height == 0) {
    printf("[ERROR] video_draw_rectangle() failed : width or height is zero \n");
    return 1;
  }

  for (uint16_t i = y; i < y + height; i++) {
    if (vg_draw_hline(x, i, width, color)) {
      printf("[ERROR] video_draw_rectangle() failed : vg_draw_hline() failed \n");
      return 1;
    }
  }

  return 0;
}

int vg_draw_xpm(xpm_map_t xpm, uint16_t x, uint16_t y) {

  xpm_image_t img;
  uint8_t *sprite_color = xpm_load(xpm, XPM_INDEXED, &img);

  for (int h = 0 ; h < img.height ; h++) {
    for (int w = 0 ; w < img.width ; w++) {
      if (vg_draw_pixel(x + w, y + h, *sprite_color) != 0) {
        printf("[ERROR] vg_draw_pixel() failed \n");
        return 1;
      }
      sprite_color++;
    }
  }

  return 0;
}

uint32_t get_red_component(uint32_t color) {
  return ((1 << mode_info.RedMaskSize) - 1) & (color >> mode_info.RedFieldPosition);
}

uint32_t get_green_component(uint32_t color) {
  return ((1 << mode_info.GreenMaskSize) - 1) & (color >> mode_info.GreenFieldPosition);
}

uint32_t get_blue_component(uint32_t color) {
  return ((1 << mode_info.BlueMaskSize) - 1) & (color >> mode_info.BlueFieldPosition);
}
