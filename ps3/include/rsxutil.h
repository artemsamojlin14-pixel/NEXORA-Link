#ifndef NEXORA_RSXUTIL_H
#define NEXORA_RSXUTIL_H

#include <ppu-types.h>
#include <rsx/rsx.h>

#define CB_SIZE 0x100000
#define HOST_SIZE (32 * 1024 * 1024)

extern gcmContextData *context;

void init_screen(void *host_addr, u32 size);
void flip(void);

#endif
