#include "player_simulation.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static int near(float a,float b){return fabsf(a-b)<0.03f;}
int main(void){
 MMPlayerSimulation sim={0};sim.motion.x=20;sim.body.position=(MMVec2){20,0};sim.body.half_size=(MMVec2){4,4};sim.body.hit_floor=1;sim.motion.was_grounded=1;
 const MMSolid floor={{{-100,40,100,50}}};MMPlayerInput move={1,0};
 MMPlayerAdvanceResult r=mm_player_simulation_advance(&sim,&MM_PLAYER_MOTION_DEFAULTS,move,1.0f/30.0f,&floor,1,NULL,0);
 assert(r.steps_run==2);assert(sim.motion.x>20);assert(sim.body.position.x==sim.motion.x);assert(near(sim.motion.vx,60));
 MMPlayerSimulation a={0},b={0};a.body.half_size=b.body.half_size=(MMVec2){2,2};a.body.hit_floor=b.body.hit_floor=1;a.motion.was_grounded=b.motion.was_grounded=1;
 mm_player_simulation_advance(&a,&MM_PLAYER_MOTION_DEFAULTS,move,1.0f/30.0f,NULL,0,NULL,0);
 mm_player_simulation_advance(&b,&MM_PLAYER_MOTION_DEFAULTS,move,1.0f/60.0f,NULL,0,NULL,0);
 mm_player_simulation_advance(&b,&MM_PLAYER_MOTION_DEFAULTS,move,1.0f/60.0f,NULL,0,NULL,0);
 assert(near(a.motion.vx,b.motion.vx));
 MMPlayerSimulation stalled={0};MMPlayerInput idle={0,0};
 r=mm_player_simulation_advance(&stalled,&MM_PLAYER_MOTION_DEFAULTS,idle,1.0f,NULL,0,NULL,0);
 assert(r.steps_run==MM_SIMULATION_MAX_CATCHUP_STEPS);assert(stalled.dropped_steps>0);
 puts("player_simulation: 3 tests passed");return 0;
}
