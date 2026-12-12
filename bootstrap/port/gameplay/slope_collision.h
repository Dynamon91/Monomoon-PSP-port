#ifndef MONOMOON_SLOPE_COLLISION_H
#define MONOMOON_SLOPE_COLLISION_H
#include "collision_world.h"

typedef struct {
    MMVec2 start;
    MMVec2 end;
} MMSlope;

/* Resolve a body that crossed onto an upward-facing line segment during the
 * last movement step. previous_position is the body centre before that step.
 * The AABB support radius is used; velocity into the slope is projected away,
 * retaining tangential motion. Returns the number of resolved contacts. */
unsigned mm_collision_resolve_slopes(MMBody *body, MMVec2 previous_position,
                                     const MMSlope *slopes, size_t slope_count);
#endif
