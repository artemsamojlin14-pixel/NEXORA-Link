#ifndef NEXORA_RSXUTIL_H
#define NEXORA_RSXUTIL_H

#include <ppu-types.h>
#include <rsx/rsx.h>

#define CB_SIZE 0x100000
#define HOST_SIZE (32 * 1024 * 1024)

extern gcmContextData *context;

void init_screen(void *host_addr, u32 size);
void flip(void);
u32 screen_width(void);
u32 screen_height(void);
void ui_clear(u32 color);
void ui_rect(s32 x, s32 y, s32 w, s32 h, u32 color);
void ui_text(s32 x, s32 y, const char *text, u32 color, u32 scale);

#endif
