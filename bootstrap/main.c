#include <pspuser.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspkernel.h>
#include <psptypes.h>

PSP_MODULE_INFO("MONOMOON_PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

static int running = 1;

static int exit_callback(int arg1, int arg2, void *common) {
    running = 0;
    return 0;
}

static int callback_thread(SceSize args, void *argp) {
    int cbid = sceKernelCreateCallback("MONOMOON Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

static void setup_callbacks(void) {
    int thid = sceKernelCreateThread("MONOMOON Callback Thread",
                                     callback_thread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
}

int main(void) {
    SceCtrlData pad;
    pspDebugScreenInit();
    setup_callbacks();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    while (running) {
        pspDebugScreenSetXY(0, 0);
        pspDebugScreenPrintf("MONOMOON - PSP PORT\n");
        pspDebugScreenPrintf("------------------------------\n\n");
        pspDebugScreenPrintf("Native PSP runtime bootstrap\n");
        pspDebugScreenPrintf("Source package recovered: 11,245 files\n");
        pspDebugScreenPrintf("Godot game logic conversion: pending\n\n");
        pspDebugScreenPrintf("This is an engineering test build,\n");
        pspDebugScreenPrintf("not yet the playable game port.\n\n");
        pspDebugScreenPrintf("Press X to exit.\n");
        sceCtrlReadBufferPositive(&pad, 1);
        if (pad.Buttons & PSP_CTRL_CROSS) running = 0;
        sceDisplayWaitVblankStart();
    }
    sceKernelExitGame();
    return 0;
}
