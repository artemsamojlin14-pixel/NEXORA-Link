#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <io/pad.h>
#include <sysutil/sysutil.h>
#include "rsxutil.h"
#include "http_server.h"

static volatile int app_running = 1;
static int selected = 0;
static int page = 0;
static int last_buttons = 0;
static int web_ready = 0;

static void exit_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME) app_running = 0;
}

static void draw_home(void)
{
    u32 w = screen_width(), h = screen_height();
    u32 s = (h >= 700) ? 3 : 2;
    s32 left = (s32)(w / 12);
    s32 top = (s32)(h / 10);
    u32 white = 0xFFF1F5FF, muted = 0xFF91A0B8;
    u32 cyan = 0xFF42D9F5, panel = 0xFF17243A, selected_color = 0xFF244C68;

    ui_clear(0xFF080D18);
    ui_rect(0, 0, (s32)w, (s32)(h / 18), 0xFF111C2E);
    ui_text(left, top, "NEXORA", cyan, s + 1);
    ui_text(left, top + (s32)(18 * s), "LINK", white, s);
    ui_text(left, top + (s32)(38 * s), "IPHONE TO PS3", muted, s - 1);

    s32 card_y = top + (s32)(90 * s);
    s32 card_h = (s32)(38 * s);
    const char *items[2] = {"IPHONE SCREEN MIRROR", "SETTINGS"};
    for (int i = 0; i < 2; ++i) {
        s32 y = card_y + i * (card_h + (s32)(12 * s));
        ui_rect(left, y, (s32)(w * 0.76f), card_h, i == selected ? selected_color : panel);
        ui_rect(left, y, (s32)(4 * s), card_h, i == selected ? cyan : 0xFF31415A);
        ui_text(left + (s32)(14 * s), y + (s32)(12 * s), items[i], white, s);
        if (i == selected) ui_text(left + (s32)(w * 0.68f), y + (s32)(12 * s), ">", cyan, s);
    }

    s32 footer = (s32)h - (s32)(34 * s);
    ui_rect(0, footer, (s32)w, (s32)(34 * s), 0xFF111C2E);
    ui_text(left, footer + (s32)(10 * s), "UP DOWN SELECT BACK", muted, s - 1);
    ui_text((s32)(w * 0.69f), footer + (s32)(10 * s), "FINAL UI", cyan, s - 1);
}

static void draw_page(void)
{
    u32 w = screen_width(), h = screen_height();
    u32 s = (h >= 700) ? 3 : 2;
    s32 x = (s32)(w / 12), y = (s32)(h / 12);
    ui_clear(0xFF080D18);
    ui_rect(0, 0, (s32)w, (s32)(h / 14), 0xFF111C2E);
    ui_text(x, y, "NEXORA LINK", 0xFF42D9F5, s);

    if (selected == 0) {
        ui_text(x, y + (s32)(30 * s), "IPHONE SCREEN MIRROR", 0xFFF1F5FF, s);
        ui_text(x, y + (s32)(70 * s), "AIRPLAY RECEIVER", 0xFF91A0B8, s - 1);
        ui_text(x, y + (s32)(96 * s), "NOT IMPLEMENTED", 0xFFFFC36A, s);
        ui_text(x, y + (s32)(132 * s), "PS3 CANNOT YET APPEAR IN", 0xFFF1F5FF, s - 1);
        ui_text(x, y + (s32)(153 * s), "IPHONE SCREEN MIRRORING", 0xFFF1F5FF, s - 1);
        ui_text(x, y + (s32)(194 * s), "NETWORK DIAGNOSTICS", 0xFF42D9F5, s - 1);
        ui_text(x, y + (s32)(220 * s), web_ready ? "LOCAL SERVICE ONLINE" : "LOCAL SERVICE OFFLINE",
                web_ready ? 0xFF42D9F5 : 0xFFFFC36A, s - 1);
        ui_text(x, y + (s32)(248 * s), http_server_get_ip(), 0xFF91A0B8, s - 1);
    } else {
        ui_text(x, y + (s32)(30 * s), "SETTINGS", 0xFFF1F5FF, s);
        ui_text(x, y + (s32)(76 * s), "NETWORK", 0xFF42D9F5, s - 1);
        ui_text(x, y + (s32)(105 * s), http_server_get_ip(), 0xFFF1F5FF, s - 1);
        ui_text(x, y + (s32)(137 * s), "HTTP STATUS SERVICE", 0xFF91A0B8, s - 1);
        ui_text(x, y + (s32)(164 * s), web_ready ? "ONLINE - PORT 8080" : "OFFLINE",
                web_ready ? 0xFF42D9F5 : 0xFFFFC36A, s - 1);
        ui_text(x, y + (s32)(206 * s), "AIRPLAY RECEIVER: NOT IMPLEMENTED", 0xFFFFC36A, s - 1);
        ui_text(x, y + (s32)(242 * s), "No video or file transfer services", 0xFF91A0B8, s - 1);
    }
    ui_text(x, (s32)(h - 28 * s), "CIRCLE - BACK", 0xFF42D9F5, s - 1);
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    void *host_addr = memalign(1024 * 1024, HOST_SIZE);
    if (!host_addr) return 1;
    if (!init_screen(host_addr, HOST_SIZE)) {
        free(host_addr);
        return 1;
    }
    ioPadInit(7);
    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL);

    while (app_running) {
        padData pad;
        memset(&pad, 0, sizeof(pad));
        ioPadGetData(0, &pad);
        int buttons = 0;
        if (pad.BTN_UP) buttons |= 1;
        if (pad.BTN_DOWN) buttons |= 2;
        if (pad.BTN_CROSS) buttons |= 4;
        if (pad.BTN_CIRCLE) buttons |= 8;
        int pressed = buttons & ~last_buttons;
        last_buttons = buttons;

        if (page == 0) {
            if (pressed & 1) selected = (selected + 1) % 2;
            if (pressed & 2) selected = (selected + 1) % 2;
            if (pressed & 4) {
                page = selected == 0 ? 1 : 2;
                if (!web_ready) web_ready = http_server_start();
            }
        } else {
            http_server_poll();
            if (pressed & 8) page = 0;
        }
        if (page == 0) draw_home();
        else draw_page();
        flip();
        sysUtilCheckCallback();
        usleep(16000);
    }
    ioPadEnd();
    http_server_stop();
    free(host_addr);
    return 0;
}
