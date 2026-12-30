#include <string.h>
#include <unistd.h>
#include <malloc.h>
#include <ppu-types.h>
#include <rsx/rsx.h>
#include <sysutil/video.h>
#include "rsxutil.h"

#define GCM_LABEL_INDEX 255

gcmContextData *context = NULL;

static u32 display_width;
static u32 display_height;
static u32 curr_fb;
static u32 depth_pitch;
static u32 depth_offset;
static u32 *depth_buffer;
static u32 color_pitch;
static u32 color_offset[2];
static u32 *color_buffer[2];
static u32 label_value = 1;
static int first_frame = 1;

static void wait_finish(void)
{
    rsxSetWriteBackendLabel(context, GCM_LABEL_INDEX, label_value);
    rsxFlushBuffer(context);
    while (*(volatile u32 *)gcmGetLabelAddress(GCM_LABEL_INDEX) != label_value)
        usleep(30);
    ++label_value;
}

static void wait_rsx_idle(void)
{
    rsxSetWriteBackendLabel(context, GCM_LABEL_INDEX, label_value);
    rsxSetWaitLabel(context, GCM_LABEL_INDEX, label_value);
    ++label_value;
    wait_finish();
}

static void set_render_target(u32 index)
{
    gcmSurface surface;
    memset(&surface, 0, sizeof(surface));

    surface.colorFormat = GCM_SURFACE_X8R8G8B8;
    surface.colorTarget = GCM_SURFACE_TARGET_0;
    surface.colorLocation[0] = GCM_LOCATION_RSX;
    surface.colorOffset[0] = color_offset[index];
    surface.colorPitch[0] = color_pitch;
    surface.depthFormat = GCM_SURFACE_ZETA_Z16;
    surface.depthLocation = GCM_LOCATION_RSX;
    surface.depthOffset = depth_offset;
    surface.depthPitch = depth_pitch;
    surface.type = GCM_SURFACE_TYPE_LINEAR;
    surface.antiAlias = GCM_SURFACE_CENTER_1;
    surface.width = display_width;
    surface.height = display_height;
    surface.x = 0;
    surface.y = 0;
    rsxSetSurface(context, &surface);
}

void init_screen(void *host_addr, u32 size)
{
    rsxInit(&context, CB_SIZE, size, host_addr);

    videoState state;
    memset(&state, 0, sizeof(state));
    videoGetState(0, 0, &state);

    videoResolution resolution;
    videoGetResolution(state.displayMode.resolution, &resolution);

    videoConfiguration config;
    memset(&config, 0, sizeof(config));
    config.resolution = state.displayMode.resolution;
    config.format = VIDEO_BUFFER_FORMAT_XRGB;
    config.pitch = resolution.width * sizeof(u32);

    wait_rsx_idle();
    videoConfigure(0, &config, NULL, 0);
    gcmSetFlipMode(GCM_FLIP_VSYNC);

    display_width = resolution.width;
    display_height = resolution.height;
    color_pitch = display_width * sizeof(u32);
    depth_pitch = display_width * sizeof(u32);

    color_buffer[0] = (u32 *)rsxMemalign(64, display_height * color_pitch);
    color_buffer[1] = (u32 *)rsxMemalign(64, display_height * color_pitch);
    depth_buffer = (u32 *)rsxMemalign(64, display_height * color_pitch * 2);

    if (!color_buffer[0] || !color_buffer[1] || !depth_buffer)
        return;

    rsxAddressToOffset(color_buffer[0], &color_offset[0]);
    rsxAddressToOffset(color_buffer[1], &color_offset[1]);
    rsxAddressToOffset(depth_buffer, &depth_offset);

    memset(color_buffer[0], 0, display_height * color_pitch);
    memset(color_buffer[1], 0, display_height * color_pitch);
    memset(depth_buffer, 0, display_height * color_pitch * 2);

    gcmSetDisplayBuffer(0, color_offset[0], color_pitch, display_width, display_height);
    gcmSetDisplayBuffer(1, color_offset[1], color_pitch, display_width, display_height);
}

u32 screen_width(void) { return display_width; }
u32 screen_height(void) { return display_height; }

void ui_clear(u32 color)
{
    if (!color_buffer[curr_fb]) return;
    u32 count = display_width * display_height;
    u32 *dst = color_buffer[curr_fb];
    for (u32 i = 0; i < count; ++i) dst[i] = color;
}

void ui_rect(s32 x, s32 y, s32 w, s32 h, u32 color)
{
    if (!color_buffer[curr_fb] || w <= 0 || h <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > (s32)display_width) w = (s32)display_width - x;
    if (y + h > (s32)display_height) h = (s32)display_height - y;
    if (w <= 0 || h <= 0) return;

    u32 *dst = color_buffer[curr_fb];
    for (s32 row = 0; row < h; ++row) {
        u32 *line = dst + (y + row) * display_width + x;
        for (s32 col = 0; col < w; ++col) line[col] = color;
    }
}

static const u8 *glyph(char c)
{
    static const u8 font[36][7] = {
        {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
        {14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
        {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
        {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
        {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},
        {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
        {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},
        {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
        {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
        {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
        {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
        {17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
        {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
        {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
        {14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
        {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
        {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
        {14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
    };
    if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    if (c >= 'A' && c <= 'Z') return font[(int)c - 'A'];
    if (c >= '0' && c <= '9') return font[26 + (int)c - '0'];
    return NULL;
}

void ui_text(s32 x, s32 y, const char *text, u32 color, u32 scale)
{
    if (!text || scale == 0) return;
    s32 origin = x;
    while (*text) {
        char c = *text++;
        if (c == '\n') { y += (s32)(9 * scale); x = origin; continue; }
        const u8 *bits = glyph(c);
        if (bits) {
            for (u32 row = 0; row < 7; ++row)
                for (u32 col = 0; col < 5; ++col)
                    if (bits[row] & (1u << (4 - col)))
                        ui_rect(x + (s32)(col * scale), y + (s32)(row * scale),
                                (s32)scale, (s32)scale, color);
        } else if (c == '-') {
            ui_rect(x, y + (s32)(3 * scale), (s32)(4 * scale), (s32)scale, color);
        } else if (c == '.') {
            ui_rect(x + (s32)(2 * scale), y + (s32)(6 * scale),
                    (s32)scale, (s32)scale, color);
        } else if (c == ':') {
            ui_rect(x + (s32)(2 * scale), y + (s32)(2 * scale), (s32)scale, (s32)scale, color);
            ui_rect(x + (s32)(2 * scale), y + (s32)(5 * scale), (s32)scale, (s32)scale, color);
        } else if (c == '/') {
            ui_rect(x + (s32)(3 * scale), y, (s32)scale, (s32)scale, color);
            ui_rect(x + (s32)(2 * scale), y + (s32)scale, (s32)scale, (s32)scale, color);
            ui_rect(x + (s32)scale, y + (s32)(2 * scale), (s32)scale, (s32)scale, color);
            ui_rect(x, y + (s32)(3 * scale), (s32)scale, (s32)scale, color);
        }
        x += (s32)(6 * scale);
    }
}

static void set_render_target(u32 index)
{
    gcmSurface surface;
    memset(&surface, 0, sizeof(surface));
    surface.colorFormat = GCM_SURFACE_X8R8G8B8;
    surface.colorTarget = GCM_SURFACE_TARGET_0;
    surface.colorLocation[0] = GCM_LOCATION_RSX;
    surface.colorOffset[0] = color_offset[index];
    surface.colorPitch[0] = color_pitch;
    surface.depthFormat = GCM_SURFACE_ZETA_Z16;
    surface.depthLocation = GCM_LOCATION_RSX;
    surface.depthOffset = depth_offset;
    surface.depthPitch = depth_pitch;
    surface.type = GCM_SURFACE_TYPE_LINEAR;
    surface.antiAlias = GCM_SURFACE_CENTER_1;
    surface.width = display_width;
    surface.height = display_height;
    surface.x = 0;
    surface.y = 0;
    rsxSetSurface(context, &surface);
}

void flip(void)
{
    if (!first_frame) {
        while (gcmGetFlipStatus() != 0) usleep(200);
        gcmResetFlipStatus();
    } else {
        gcmResetFlipStatus();
    }

    gcmSetFlip(context, curr_fb);
    rsxFlushBuffer(context);
    gcmSetWaitFlip(context);

    curr_fb ^= 1;
    set_render_target(curr_fb);
    first_frame = 0;
}
