#include <pspuser.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspkernel.h>
#include <psptypes.h>
#include "port/gameplay/player_simulation.h"

PSP_MODULE_INFO("MONOMOON_PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

static volatile int running=1;
static int exit_callback(int a,int b,void*c){(void)a;(void)b;(void)c;running=0;return 0;}
static int callback_thread(SceSize a,void*p){
 (void)a;(void)p;int id=sceKernelCreateCallback("MONOMOON Exit Callback",exit_callback,NULL);
 if(id>=0)sceKernelRegisterExitCallback(id);sceKernelSleepThreadCB();return 0;
}
static void setup_callbacks(void){
 int id=sceKernelCreateThread("MONOMOON Callback Thread",callback_thread,0x11,0xFA0,0,0);
 if(id>=0)sceKernelStartThread(id,0,0);
}

int main(void){
 SceCtrlData pad;
 MMPlayerSimulation sim={0};
 MMPlayerInput input={0.0f,0};
 const MMSolid world[]={
  {{-32.0f,260.0f,512.0f,300.0f}},
  {{-32.0f,-40.0f,0.0f,300.0f}},
  {{480.0f,-40.0f,512.0f,300.0f}}
 };
 const MMSlope slopes[]={{{220.0f,235.0f},{400.0f,190.0f}}};
 const float screen_floor=260.0f;
 uint32_t previous_us=sceKernelGetSystemTimeLow();
 int previous_jump=0;
 sim.motion.x=96.0f;sim.motion.y=screen_floor-12.0f;
 sim.body.position=(MMVec2){sim.motion.x,sim.motion.y};
 sim.body.half_size=(MMVec2){8.0f,12.0f};
 sim.body.hit_floor=1;sim.motion.was_grounded=1;
 pspDebugScreenInit();setup_callbacks();
 sceCtrlSetSamplingCycle(0);sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
 while(running){
  uint32_t now_us=sceKernelGetSystemTimeLow();
  float frame_seconds=(uint32_t)(now_us-previous_us)/1000000.0f;
  int jump_now;
  previous_us=now_us;
  sceCtrlReadBufferPositive(&pad,1);
  input.horizontal=0.0f;
  {
   float axis=((float)pad.Lx-128.0f)/127.0f;
   if(axis>0.4f)input.horizontal=1.0f;
   else if(axis< -0.4f)input.horizontal=-1.0f;
  }
  if(pad.Buttons&PSP_CTRL_LEFT)input.horizontal=-1.0f;
  if(pad.Buttons&PSP_CTRL_RIGHT)input.horizontal=1.0f;
  jump_now=(pad.Buttons&PSP_CTRL_CROSS)!=0;
  input.jump_pressed=jump_now&&!previous_jump;previous_jump=jump_now;
  mm_player_simulation_advance(&sim,&MM_PLAYER_MOTION_DEFAULTS,input,
                               frame_seconds,world,sizeof(world)/sizeof(world[0]),
                               slopes,sizeof(slopes)/sizeof(slopes[0]));
  if(pad.Buttons&PSP_CTRL_START)running=0;

  pspDebugScreenClear();pspDebugScreenSetXY(0,0);
  pspDebugScreenPrintf("MONOMOON - NATIVE PSP PHYSICS HARNESS\n");
  pspDebugScreenPrintf("--------------------------------------\n\n");
  pspDebugScreenPrintf("Test arena: static walls, floor, upward ramp\n");
  pspDebugScreenPrintf("Not an original game level or complete port.\n\n");
  pspDebugScreenPrintf("Analog / D-pad : move\nX              : jump\nSTART          : exit\n\n");
  pspDebugScreenPrintf("Position : %7.2f, %7.2f\n",sim.motion.x,sim.motion.y);
  pspDebugScreenPrintf("Velocity : %7.2f, %7.2f\n",sim.motion.vx,sim.motion.vy);
  pspDebugScreenPrintf("Grounded : %s\n",sim.body.hit_floor?"yes":"no");
  pspDebugScreenPrintf("Air jumps: %u / %u\n",sim.motion.air_jumps_used,
                       MM_PLAYER_MOTION_DEFAULTS.max_air_jumps);
  pspDebugScreenPrintf("Fixed steps: 60 Hz | dropped: %lu\n",
                       (unsigned long)sim.dropped_steps);
  pspDebugScreenPrintf("\nRecovered defaults:\nAcceleration 1800 | friction 2000 | gravity 980\n");
  pspDebugScreenPrintf("Walk 160 | jump 220 | fall cap 400\nDeadzone 0.4 | jump buffer 100 ms | coyote 100 ms\n");
  sceDisplayWaitVblankStart();
 }
 sceKernelExitGame();return 0;
}
