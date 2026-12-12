#include "player_motion.h"
const MMPlayerMotionConfig MM_PLAYER_MOTION_DEFAULTS = {
    1800.0f, 1800.0f, 160.0f, 225.0f, 100.0f, 2000.0f, 1750.0f,
    0.0f, 980.0f, 400.0f, 220.0f, 0.1f, 100u, 1u
};
static float move_toward(float v, float target, float amount) {
    if (v < target) { v += amount; return v > target ? target : v; }
    if (v > target) { v -= amount; return v < target ? target : v; }
    return target;
}
static uint32_t seconds_to_ms(float seconds) {
    return (uint32_t)(seconds * 1000.0f + 0.5f);
}
void mm_player_motion_step(MMPlayerMotion *p, const MMPlayerMotionConfig *cfg,
    float direction, int jump_pressed, int grounded, uint32_t now_ms, float dt) {
    if (!p || !cfg || dt <= 0.0f) return;
    if (direction > 1.0f) direction = 1.0f;
    if (direction < -1.0f) direction = -1.0f;
    if (jump_pressed) p->jump_buffer_until_ms = now_ms + cfg->input_buffer_ms;
    if (grounded) {
        p->air_jumps_used = 0;
        p->coyote_until_ms = 0;
        p->launched = 0;
    } else if (p->was_grounded) {
        p->coyote_until_ms = now_ms + seconds_to_ms(cfg->coyote_time_seconds);
    }
    const int buffered = p->jump_buffer_until_ms != 0 &&
        (int32_t)(p->jump_buffer_until_ms - now_ms) >= 0;
    const int coyote = p->coyote_until_ms != 0 &&
        (int32_t)(p->coyote_until_ms - now_ms) >= 0;
    const int from_floor = grounded || coyote;
    const int may_air_jump = p->air_jumps_used < cfg->max_air_jumps;
    if (buffered && (from_floor || may_air_jump)) {
        p->vy = -cfg->jump_speed;
        if (!from_floor) p->air_jumps_used++;
        p->jump_buffer_until_ms = 0;
        p->coyote_until_ms = 0;
        grounded = 0;
    } else if (!grounded) {
        p->vy += cfg->gravity * dt;
        if (p->vy > cfg->max_fall_speed) p->vy = cfg->max_fall_speed;
    } else {
        p->vy = 0.0f;
    }
    if (p->dizzy) direction = -direction;
    const float max_speed = p->lit ? cfg->max_lit_speed :
        (p->dizzy ? cfg->max_dizzy_speed : cfg->default_max_speed);
    if (p->vx > max_speed || p->vx < -max_speed) {
        const float decel = grounded ? cfg->deceleration_past_max_speed :
            (p->launched ? cfg->launched_air_friction : cfg->air_friction);
        p->vx = move_toward(p->vx, direction * max_speed, decel * dt);
    } else if (direction != 0.0f) {
        p->vx = move_toward(p->vx, direction * max_speed, cfg->acceleration * dt);
    } else if (grounded) {
        p->vx = move_toward(p->vx, 0.0f, cfg->friction * dt);
    } else {
        const float decel = p->launched ? cfg->launched_air_friction : cfg->air_friction;
        p->vx = move_toward(p->vx, 0.0f, decel * dt);
    }
    p->was_grounded = grounded ? 1u : 0u;
}
