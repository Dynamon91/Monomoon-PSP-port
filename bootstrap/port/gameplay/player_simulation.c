#include "player_simulation.h"
static const float FIXED_DT=1.0f/60.0f;
MMPlayerAdvanceResult mm_player_simulation_advance(MMPlayerSimulation *s,const MMPlayerMotionConfig *cfg,MMPlayerInput in,float frame_dt,const MMSolid *solids,size_t solid_count,const MMSlope *slopes,size_t slope_count){
 MMPlayerAdvanceResult out={0u,0u,0.0f};
 if(!s||!cfg||frame_dt<=0.0f||(!solids&&solid_count)||(!slopes&&slope_count))return out;
 if(frame_dt>0.25f)frame_dt=0.25f;
 s->accumulated_seconds+=frame_dt;
 if(in.jump_pressed)s->jump_queued=1u;
 while(s->accumulated_seconds+0.000001f>=FIXED_DT&&out.steps_run<MM_SIMULATION_MAX_CATCHUP_STEPS){
  int grounded=s->body.hit_floor!=0;
  s->simulation_time_ms=(uint32_t)(((uint64_t)s->simulation_ticks*1000u)/MM_SIMULATION_HZ);
  mm_player_motion_step(&s->motion,cfg,in.horizontal,s->jump_queued!=0u&&out.steps_run==0,grounded,s->simulation_time_ms,FIXED_DT);
  s->body.position.x=s->motion.x;s->body.position.y=s->motion.y;
  s->body.velocity.x=s->motion.vx;s->body.velocity.y=s->motion.vy;
  out.slope_contacts+=mm_collision_move_with_slopes(&s->body,solids,solid_count,slopes,slope_count,FIXED_DT,10u);
  s->motion.x=s->body.position.x;s->motion.y=s->body.position.y;
  s->motion.vx=s->body.velocity.x;s->motion.vy=s->body.velocity.y;
  s->accumulated_seconds-=FIXED_DT;if(s->accumulated_seconds<0.0f)s->accumulated_seconds=0.0f;if(out.steps_run==0)s->jump_queued=0u;++s->simulation_ticks;++out.steps_run;
 }
 if(s->accumulated_seconds>=FIXED_DT){unsigned dropped=(unsigned)(s->accumulated_seconds/FIXED_DT);s->dropped_steps+=dropped;s->accumulated_seconds-=dropped*FIXED_DT;}
 s->simulation_time_ms=(uint32_t)(((uint64_t)s->simulation_ticks*1000u)/MM_SIMULATION_HZ);
 out.interpolation_alpha=s->accumulated_seconds/FIXED_DT;return out;
}
