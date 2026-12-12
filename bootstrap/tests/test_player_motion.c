#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../port/gameplay/player_motion.h"
static int nearf(float a,float b,float e){return fabsf(a-b)<=e;}
int main(void){
 MMPlayerMotion p={0}; const MMPlayerMotionConfig*c=&MM_PLAYER_MOTION_DEFAULTS;
 mm_player_motion_step(&p,c,1,0,1,1000,1.0f/60); assert(nearf(p.vx,30,.01f));
 p.vx=100; mm_player_motion_step(&p,c,0,0,1,1017,1.0f/60); assert(nearf(p.vx,66.6667f,.02f));
 p=(MMPlayerMotion){0}; mm_player_motion_step(&p,c,0,1,1,2000,1.0f/60); assert(nearf(p.vy,-220,.01f)); assert(!p.jump_buffer_until_ms);
 p=(MMPlayerMotion){0}; mm_player_motion_step(&p,c,0,0,0,3000,1.0f/60); assert(nearf(p.vy,980.0f/60,.01f)); p.vy=399; mm_player_motion_step(&p,c,0,0,0,3017,1.0f/60); assert(nearf(p.vy,400,.01f));
 p=(MMPlayerMotion){0}; p.air_jumps_used=1; mm_player_motion_step(&p,c,0,1,0,4000,1.0f/60); assert(p.jump_buffer_until_ms==4100); mm_player_motion_step(&p,c,0,0,1,4050,1.0f/60); assert(nearf(p.vy,-220,.01f));
 p=(MMPlayerMotion){0}; p.was_grounded=1; mm_player_motion_step(&p,c,0,0,0,5000,1.0f/60); assert(p.coyote_until_ms==5100); mm_player_motion_step(&p,c,0,1,0,5050,1.0f/60); assert(nearf(p.vy,-220,.01f));
 p=(MMPlayerMotion){0}; mm_player_motion_step(&p,c,0,1,0,6000,1.0f/60); assert(p.air_jumps_used==1); p.vy=-80; mm_player_motion_step(&p,c,0,1,0,6017,1.0f/60); assert(p.vy>-80 && p.vy<0); assert(p.jump_buffer_until_ms==6117);
 p=(MMPlayerMotion){0}; p.vx=120; p.launched=1; mm_player_motion_step(&p,c,0,0,0,7000,1.0f/60); assert(nearf(p.vx,120,.01f)); mm_player_motion_step(&p,c,0,0,1,7017,1.0f/60); assert(!p.launched);
 puts("player_motion: 8 tests passed"); return 0;
}
