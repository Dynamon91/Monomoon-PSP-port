#ifndef MONOMOON_PLAYER_SIMULATION_H
#define MONOMOON_PLAYER_SIMULATION_H
#include "player_motion.h"
#include "slope_collision.h"
#define MM_SIMULATION_HZ 60u
#define MM_SIMULATION_MAX_CATCHUP_STEPS 5u
typedef struct { MMPlayerMotion motion; MMBody body; float accumulated_seconds; uint32_t simulation_time_ms; uint32_t simulation_ticks; uint32_t dropped_steps; uint8_t jump_queued; } MMPlayerSimulation;
typedef struct { float horizontal; int jump_pressed; } MMPlayerInput;
typedef struct { unsigned steps_run; unsigned slope_contacts; float interpolation_alpha; } MMPlayerAdvanceResult;
MMPlayerAdvanceResult mm_player_simulation_advance(MMPlayerSimulation *simulation,const MMPlayerMotionConfig *config,MMPlayerInput input,float frame_seconds,const MMSolid *solids,size_t solid_count,const MMSlope *slopes,size_t slope_count);
#endif
