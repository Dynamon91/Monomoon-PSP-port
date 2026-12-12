#ifndef MONOMOON_COLLISION_WORLD_H
#define MONOMOON_COLLISION_WORLD_H
#include <stddef.h>
#include <stdint.h>
typedef struct { float left, top, right, bottom; } MMAabb;
typedef struct { float x, y; } MMVec2;
typedef struct { MMAabb bounds; } MMSolid;
typedef struct {
    MMVec2 position, half_size, velocity;
    uint8_t hit_left, hit_right, hit_ceiling, hit_floor;
} MMBody;
/* Axis-aligned static-solid sweep with iterative tangential sliding.
 * Slopes and dynamic-object pushes are not represented by this first API. */
void mm_collision_move_aabb(MMBody *body, const MMSolid *solids,
                            size_t solid_count, float delta_seconds,
                            unsigned max_resolve_attempts);
int mm_aabb_overlaps(MMAabb a, MMAabb b);
#endif
