#include <pspuser.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspkernel.h>
#include <psptypes.h>
#include "port/gameplay/player_motion.h"
PSP_MODULE_INFO("MONOMOON_PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
static volatile int running = 1;
static int exit_callback(int a,int b,void*c){(void)a;(void)b;(void)c;running=0;return 0;}
static int callback_thread(SceSize a,void*p){(void)a;(void)p;int id=sceKernelCreateCallback("MONOMOON Exit Callback",exit_callback,NULL);if(id>=0)sceKernelRegisterExitCallback(id);sceKernelSleepThreadCB();return 0;}
static void setup_callbacks(void){int id=sceKernelCreateThread("MONOMOON Callback Thread",callback_thread,0x11,0xFA0,0,0);if(id>=0)sceKernelStartThread(id,0,0);}
int main(void){
 SceCtrlData pad; MMPlayerMotion player={0}; const MMPlayerMotionConfig*cfg=&MM_PLAYER_MOTION_DEFAULTS;
 const float dt=1.0f/60.0f, floor_y=210.0f; uint32_t now_ms=0; int previous_cross=0,grounded=1;
 player.x=240.0f;player.y=floor_y;player.was_grounded=1;
 pspDebugScreenInit();setup_callbacks();sceCtrlSetSamplingCycle(0);sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
 while(running){
  float axis,direction=0.0f;int cross_now,jump_pressed;
  sceCtrlReadBufferPositive(&pad,1);axis=((float)pad.Lx-128.0f)/127.0f;
  if(axis>0.4f)direction=1.0f;else if(axis< -0.4f)direction=-1.0f;
  if(pad.Buttons&PSP_CTRL_LEFT)direction=-1.0f;
  if(pad.Buttons&PSP_CTRL_RIGHT)direction=1.0f;
  cross_now=(pad.Buttons&PSP_CTRL_CROSS)!=0;jump_pressed=cross_now&&!previous_cross;previous_cross=cross_now;
  mm_player_motion_step(&player,cfg,direction,jump_pressed,grounded,now_ms,dt);
  player.x+=player.vx*dt;player.y+=player.vy*dt;
  if(player.y>=floor_y){player.y=floor_y;player.vy=0.0f;grounded=1;}else grounded=0;
  if(player.x<8.0f)player.x=8.0f;
  if(player.x>472.0f)player.x=472.0f;
  pspDebugScreenClear();pspDebugScreenSetXY(0,0);
  pspDebugScreenPrintf("MONOMOON - PSP NATIVE MOTION HARNESS\n");
  pspDebugScreenPrintf("------------------------------------\n\n");
  pspDebugScreenPrintf("Physics test harness; not a playable level.\n\n");
  pspDebugScreenPrintf("Analog / D-pad : move\nX              : jump\nSTART          : exit\n\n");
  pspDebugScreenPrintf("Position : %7.2f, %7.2f\n",player.x,player.y);
  pspDebugScreenPrintf("Velocity : %7.2f, %7.2f\n",player.vx,player.vy);
  pspDebugScreenPrintf("Grounded : %s\n",grounded?"yes":"no");
  pspDebugScreenPrintf("Air jumps: %u / %u\n",player.air_jumps_used,cfg->max_air_jumps);
  pspDebugScreenPrintf("Clock    : %lu ms\n",(unsigned long)now_ms);
  pspDebugScreenPrintf("\nRecovered defaults:\nAcceleration 1800 | friction 2000 | gravity 980\n");
  pspDebugScreenPrintf("Walk 160 | jump 220 | fall cap 400\nDeadzone 0.4 | jump buffer 100 ms | coyote 100 ms\n");
  if(pad.Buttons&PSP_CTRL_START)running=0;
  now_ms+=17;sceDisplayWaitVblankStart();
 }
 sceKernelExitGame();return 0;
}
