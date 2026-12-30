#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <io/pad.h>
#include <sysutil/sysutil.h>
#include "rsxutil.h"
#include "http_server.h"
#include "qrcodegen.h"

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
    ui_text(left, top + (s32)(38 * s), "PS3 REMOTE HUB", muted, s - 1);

    s32 card_y = top + (s32)(82 * s);
    s32 card_h = (s32)(29 * s);
    const char *items[5] = {"XMB STREAM", "GAME STREAM", "MEDIA TRANSFER", "SETTINGS", "IPHONE WEB LINK"};
    for (int i = 0; i < 5; ++i) {
        s32 y = card_y + i * (card_h + (s32)(8 * s));
        ui_rect(left, y, (s32)(w * 0.70f), card_h, i == selected ? selected_color : panel);
        ui_rect(left, y, (s32)(4 * s), card_h, i == selected ? cyan : 0xFF31415A);
        ui_text(left + (s32)(14 * s), y + (s32)(9 * s), items[i], white, s);
        if (i == selected) ui_text(left + (s32)(w * 0.61f), y + (s32)(9 * s), ">", cyan, s);
    }

    s32 footer = (s32)h - (s32)(34 * s);
    ui_rect(0, footer, (s32)w, (s32)(34 * s), 0xFF111C2E);
    ui_text(left, footer + (s32)(10 * s), "UP DOWN SELECT BACK", muted, s - 1);
    ui_text((s32)(w * 0.69f), footer + (s32)(10 * s), "BUILD 0.4", cyan, s - 1);
}

static void draw_qr(int x, int y, int scale, const uint8_t qr[])
{
    int size = qrcodegen_getSize(qr);
    int quiet = 4;
    ui_rect(x, y, (size + quiet * 2) * scale, (size + quiet * 2) * scale, 0xFFFFFFFF);
    for (int yy = 0; yy < size; ++yy)
        for (int xx = 0; xx < size; ++xx)
            if (qrcodegen_getModule(qr, xx, yy))
                ui_rect(x + (xx + quiet) * scale, y + (yy + quiet) * scale,
                        scale, scale, 0xFF080D18);
}

static void draw_page(void)
{
    u32 w = screen_width(), h = screen_height();
    u32 s = (h >= 700) ? 3 : 2;
    s32 x = (s32)(w / 12), y = (s32)(h / 12);
    ui_clear(0xFF080D18);
    ui_rect(0, 0, (s32)w, (s32)(h / 14), 0xFF111C2E);
    ui_text(x, y, "NEXORA LINK", 0xFF42D9F5, s);
    ui_text(x, y + (s32)(27 * s), "IPHONE QR CONNECT", 0xFFF1F5FF, s);

    if (selected == 4) {
        char url[96];
        uint8_t temp[qrcodegen_BUFFER_LEN_FOR_VERSION(10)];
        uint8_t qr[qrcodegen_BUFFER_LEN_FOR_VERSION(10)];
        const char *ip = http_server_get_ip();
        snprintf(url, sizeof(url), "http://%s:8080/", ip);
        int qr_ok = web_ready && strcmp(ip, "IP unavailable") != 0 &&
            qrcodegen_encodeText(url, temp, qr, qrcodegen_Ecc_MEDIUM, 1, 10,
                                 qrcodegen_Mask_AUTO, true);

        ui_text(x, y + (s32)(62 * s), web_ready ? "SERVER ONLINE" : "SERVER OFFLINE",
                web_ready ? 0xFF42D9F5 : 0xFFFFC36A, s - 1);
        ui_text(x, y + (s32)(82 * s), url, 0xFF91A0B8, s - 1);

        if (qr_ok) {
            int scale = (h >= 700) ? 5 : 3;
            int box = (qrcodegen_getSize(qr) + 8) * scale;
            int qx = ((int)w - box) / 2;
            int qy = (int)(h * 0.36f);
            draw_qr(qx, qy, scale, qr);
            ui_text(x, (s32)(h * 0.36f) + box + 8, "SCAN WITH IPHONE CAMERA", 0xFF42D9F5, s - 1);
        } else {
            ui_text(x, (s32)(h * 0.48f), "QR NOT AVAILABLE - CHECK NETWORK", 0xFFFFC36A, s - 1);
        }
        ui_text(x, (s32)(h * 0.88f), "IPHONE AND PS3 MUST SHARE WIFI", 0xFF91A0B8, s - 1);
    } else {
        ui_text(x, y + (s32)(62 * s), "FEATURE NOT AVAILABLE", 0xFFFFC36A, s);
        ui_text(x, y + (s32)(90 * s), "SERVICE IS STILL IN DEVELOPMENT", 0xFF91A0B8, s - 1);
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
            if (pressed & 1) selected = (selected + 4) % 5;
            if (pressed & 2) selected = (selected + 1) % 5;
            if (pressed & 4) {
                page = 1;
                if (selected == 4 && !web_ready)
                    web_ready = http_server_start();
            }
        } else {
            if (selected == 4 && web_ready) http_server_poll();
            if ((pressed & 4) && selected == 4 && !web_ready)
                web_ready = http_server_start();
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
