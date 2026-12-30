#include <malloc.h>
#include <stdlib.h>
#include <io/pad.h>
#include <sysutil/msg.h>
#include <sysutil/sysutil.h>
#include "rsxutil.h"

static volatile int dialog_result = 0;

extern "C" {

static void dialog_callback(msgButton button, void *userdata)
{
    (void)userdata;
    if (button == MSG_DIALOG_BTN_OK || button == MSG_DIALOG_BTN_ESCAPE)
        dialog_result = 1;
    else if (button == MSG_DIALOG_BTN_NONE)
        dialog_result = 1;
}

static void exit_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME)
        dialog_result = 1;
}

static void program_exit_callback(void)
{
    if (context) {
        gcmSetWaitFlip(context);
        rsxFinish(context, 1);
    }
}
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    void *host_addr = memalign(1024 * 1024, HOST_SIZE);
    if (!host_addr)
        return 1;

    init_screen(host_addr, HOST_SIZE);
    ioPadInit(7);
    atexit(program_exit_callback);
    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, exit_callback, NULL);

    const msgType type = (msgType)(MSG_DIALOG_NORMAL | MSG_DIALOG_BTN_TYPE_OK);
    const char *message =
        "NEXORA Link\n"
        "PS3 application shell is running.\n\n"
        "Network service: not enabled yet.\n"
        "Media streaming: not implemented yet.\n\n"
        "This test confirms the app can start.";

    if (msgDialogOpen2(type, message, dialog_callback, NULL, NULL) < 0)
        return 2;

    while (!dialog_result) {
        sysUtilCheckCallback();
        flip();
    }

    msgDialogAbort();
    free(host_addr);
    return 0;
}
