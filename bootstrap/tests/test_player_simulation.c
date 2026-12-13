#include "player_simulation.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static int near(float a,float b){return fabsf(a-b)<0.03f;}
int main(void){
 MMPlayerSimulation sim={0};sim.motion.x=20;sim.body.position=(MMVec2){20,0};sim.body.half_size=(MMVec2){4,4};sim.body.hit_floor=1;sim.motion.was_grounded=1;
 const MMSolid floor={{-100,40,100,50}};MMPlayerInput move={1,0};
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
 MMPlayerSimulation clock={0};
 for(unsigned i=0;i<60u;++i){
  r=mm_player_simulation_advance(&clock,&MM_PLAYER_MOTION_DEFAULTS,idle,1.0f/60.0f,NULL,0,NULL,0);
  assert(r.steps_run==1);
 }
 assert(clock.simulation_ticks==60u);assert(clock.simulation_time_ms==1000u);
 MMPlayerSimulation queued={0};queued.body.hit_floor=1;queued.motion.was_grounded=1;
 MMPlayerInput jump={0,1};r=mm_player_simulation_advance(&queued,&MM_PLAYER_MOTION_DEFAULTS,jump,1.0f/120.0f,NULL,0,NULL,0);
 assert(r.steps_run==0);assert(queued.jump_queued!=0u);
 jump.jump_pressed=0;r=mm_player_simulation_advance(&queued,&MM_PLAYER_MOTION_DEFAULTS,jump,1.0f/120.0f,NULL,0,NULL,0);
 assert(r.steps_run==1);assert(queued.motion.vy<0.0f);assert(queued.jump_queued==0u);
 MMPlayerSimulation resting={0};resting.motion.x=0;resting.motion.y=6;resting.body.position=(MMVec2){0,6};resting.body.half_size=(MMVec2){3,4};
 const MMSolid ground={{-20,10,20,20}};
 for(unsigned i=0;i<8u;++i)mm_player_simulation_advance(&resting,&MM_PLAYER_MOTION_DEFAULTS,idle,1.0f/60.0f,&ground,1,NULL,0);
 assert(resting.body.hit_floor!=0);
 puts("player_simulation: 5 tests passed");return 0;
}
