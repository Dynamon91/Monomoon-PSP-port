#ifndef MONOMOON_PLAYER_MOTION_H
#define MONOMOON_PLAYER_MOTION_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    float x, y, vx, vy;
    uint32_t jump_buffer_until_ms, coyote_until_ms;
    uint8_t air_jumps_used, was_grounded, launched, lit, dizzy;
} MMPlayerMotion;
typedef struct {
    float acceleration, deceleration_past_max_speed, default_max_speed;
    float max_lit_speed, max_dizzy_speed, friction, air_friction;
    float launched_air_friction, gravity, max_fall_speed, jump_speed;
    float coyote_time_seconds;
    uint32_t input_buffer_ms;
    uint8_t max_air_jumps;
} MMPlayerMotionConfig;
extern const MMPlayerMotionConfig MM_PLAYER_MOTION_DEFAULTS;
/* direction is -1, 0, or +1 after the original 0.4 input deadzone. */
void mm_player_motion_step(MMPlayerMotion *player, const MMPlayerMotionConfig *config,
    float direction, int jump_pressed, int grounded, uint32_t now_ms, float delta_seconds);
#ifdef __cplusplus
}
#endif
#endif
